#include "MemoryRiver_formal.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>


//每一条：key-value
template <class Key, class Value>
struct Entry
{
    Key k;
    Value v;
    int compare(const Entry<Key, Value> &A) const 
    {
        if(k < A.k) return -1;
        if(k > A.k) return 1;
        if(k == A.k)
        {
            if(v < A.v) return -1;
            if(v > A.v) return 1;
            if(v == A.v) return 0;
        }
    }
};
//每一块：一堆entry
template <class Key, class Value>
struct Block_head
{
    int cnt_entry = 0;
    int nxt;
    Entry<Key, Value> lst;
    int body_site = 0;//在body文件中的哪里
};
template <class Key, class Value, int BLOCK_SIZE = 512>
struct Block_body
{
    Entry<Key, Value> e[BLOCK_SIZE + 1];
};
//真正按照顺序排序的块的head的顺序（和nxt一致，但是和head文件顺序不一致——原因是文件中只能在最后追加）
template <class Key, class Value>
struct Block_dirctory
{
    Block_head<Key, Value> h;
    int head_site;//这个块的head在head文件中的位置
};

template <class Key, class Value, int BLOCK_SIZE = 512>
class FileRestoration
{
    private:
        int head = -1;
        MemoryRiver<Block_head<Key, Value>, 1> headfile;
        MemoryRiver<Block_body<Key, Value, BLOCK_SIZE>, 1> bodyfile;
        std::vector<Block_dirctory<Key, Value> > dir;
    
    public:
        int headnumber(int x)
        {
            return (int)sizeof(int) + x * (int)sizeof(Block_head<Key, Value>);
        }
        int bodynumber(int x)
        {
            return (int)sizeof(int) + x * (int)sizeof(Block_body<Key, Value>);
        }
        FileRestoration() : head(-1){}
        FileRestoration(const std::string &headfile_name, const std::string &bodyfile_name)//打开模板类型对应的文件，初始化head和cnt_block dir
        {
            headfile(headfile_name);
            bodyfile(bodyfile_name);
            std::error_code tmp;
            headfile.initialise(headfile_name);
            if(std::filesystem::exists(headfile_name, tmp))
            {
                headfile.get_info(head, 1);
            }
            else
            {
                head = -1;
                headfile.write_info(head, 1);
            }
            dir.clear();
            int cur = head;//headfile中的编号
            Block_head<Key, Value> curhead;
            while(curhead != -1)
            {
                headfile.read(curhead, headnumber(cur));
                if(curhead.cnt_entry)//防止空的block
                {
                    dir.push_back(Block_dirctory<Key, Value>{curhead, cur});
                }
                cur = curhead.nxt;
            }
        }
        //二分出来在哪个块——第一个最后一个entry>=cur
        int binary_outsideblock(const Entry<Key, Value> cur)
        {
            int l = 0, r = dir.size();
            while(l < r)
            {
                int mid = (l + r) / 2;
                if(dir[mid].h.lst < cur)
                {
                    l = mid + 1;
                }
                else 
                {
                    r = mid;
                }
            }
            return l;
        }
        //二分出来再块内的哪一个entry前面————也是>=
        int binary_insideblock(int n, Block_body<Key, Value> curbody, Entry<Key, Value> cur)
        {
            int l = 0, r = n;
            while(l < r)
            {
                int mid = (l + r)/2;
                if(curbody.e[mid] < cur)
                {
                    l = mid + 1;
                }
                else 
                {
                    r = mid;
                }
            }
            return l;
        }
        void insert_entry(Entry<Key, Value> cur)
        {
            if(dir.size() >= 1)
            {
                int dir_index = binary_outsideblock(cur);
                if(dir_index == dir.size()) dir_index--;
                Block_head<Key, Value> curhead = dir[dir_index].h;
                Block_body<Key, Value> curbody;
                bodyfile.read(curbody, bodynumber(curhead.body_site));

                int body_index = binary_insideblock(curhead.cnt_entry, curbody, cur);
                for(int i = curhead.cnt_entry; i > body_index; i--)
                {
                    curbody.e[i] = curbody.e[i - 1];
                }
                curbody.e[body_index] = cur;
                curhead.cnt_entry++;
                curhead.lst = curbody.e[curhead.cnt_entry - 1];
                bodyfile.update(curbody, bodynumber(curhead.body_site));
                headfile.update(curhead, headnumber(dir[dir_index].head_site));
                if(curhead.cnt_entry > BLOCK_SIZE)
                {
                    split(dir_index, curbody);
                }
                return;
            }
            Block_body<Key, Value> curbody;
            curbody.e[0] = cur;
            Block_head<Key, Value> curhead = {1, -1, cur, addbody_in_file(curbody)};
            head = addhead_in_file(curhead);
            headfile.write_info(head, 1);
            dir.push_back(Block_dirctory<Key, Value>{curhead, head});
        }
        void delete_entry();
        void find_entry();
    
        int addbody_in_file(Block_body<Key, Value> curbody)
        {
            int index = bodyfile.write(curbody);
            index -= (int)sizeof(int);
            index /= (int)sizeof(Block_body<Key, Value, BLOCK_SIZE>);
            return index;
        }
        int addhead_in_file(Block_head<Key, Value> curhead)
        {
            int index = bodyfile.write(curhead);
            index -= (int)sizeof(int);
            index /= (int)sizeof(Block_head<Key, Value>);
            return index;
        }
        void split(int dir_index, Block_body<Key, Value, BLOCK_SIZE> curbody)
        {
            Block_head<Key, Value> newhead, curhead = dir[dir_index].h;
            Block_body<Key, Value, BLOCK_SIZE> newbody;
            Block_dirctory<Key, Value> newdir;
            int prevcnt = curhead.cnt_entry;
            int cnt1 = prevcnt / 2, cnt2 = prevcnt - cnt1;
            for(int i = cnt1; i < prevcnt; i++)
            {
                newbody.e[i - cnt1] = curbody.e[i];
            }
            newhead.body_site = addbody_in_file(newbody);
            newhead.cnt_entry  = cnt2; curhead.cnt_entry = cnt1;
            newhead.lst = curhead.lst; curhead.lst = curbody.e[cnt1 - 1];
            newhead.nxt = curhead.nxt; 
            curhead.nxt = addhead_in_file(newhead);
            bodyfile.update(curbody, bodynumber(curhead.body_site));
            headfile.update(curhead, headnumber(dir[dir_index].head_site));
            dir.insert(dir.begin() + 1 + dir_index, Block_dirctory<Key, Value>{newhead, curhead.nxt});
        }
};

int main()
{
    int n;
    std::cin >> n;
    
    while(n--)
    {
        std::string op,index,value;
        std::cin >> op >> index;
        if(op == "insert")
        {
            std::cin >> value;

        }
        else if(op == "find")
        {

        }
        else if(op == "delete")
        {
            std::cin >> value;
        }
    }
    return 0;
}