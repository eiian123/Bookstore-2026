#ifndef BPT_MEMORYRIVER_HPP
#define BPT_MEMORYRIVER_HPP

#include <filesystem>
#include <fstream>
#include <system_error>

using std::string;
using std::fstream;
using std::ifstream;
using std::ofstream;

template<class T, int info_len = 2>
class MemoryRiver {
private:
    /* your code here */
    fstream file;
    string file_name;
    int sizeofT = sizeof(T);
public:
    MemoryRiver() = default;

    MemoryRiver(const string& file_name) : file_name(file_name) {}

    ~MemoryRiver()
    {
        if(file.is_open()) file.close();
    }

    void initialise(string FN = "") {
        if (FN != "") file_name = FN;
        std::error_code er;//防止throw直接中断了***************************
        if(std::filesystem::exists(file_name,er))
        {
            file.open(file_name,std::ios::in | std::ios::out );
            return;
        }
        file.open(file_name, std::ios::out);//std::ios::out单独出现，表示清空**********************
        int tmp = 0;
        for (int i = 0; i < info_len; ++i)
            file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
        file.close();
        file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
    }

    //读出第n个int的值赋给tmp，1_base
    void get_info(int &tmp, int n) {
        if (n > info_len) return;
        /* your code here */
        //file.open(file_name);//可以不写std::ios::in | std::ios::out | std::ios::binary！
        file.seekg((n - 1) * sizeof(int));
        //file >> tmp;
        file.read(reinterpret_cast<char *>(&tmp),sizeof(int));
        //file.close();
    }

    //将tmp写入第n个int的位置，1_base
    void write_info(int tmp, int n) {
        if (n > info_len) return;
        /* your code here */
        //file.open(file_name, std::ios::in | std::ios::out);//这里必须先in，要不然就清空了******************
        file.seekp((n - 1) * sizeof(int));
        file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
        //file.close();
    }

    //在文件合适位置写入类对象t，并返回写入的位置索引index
    //位置索引意味着当输入正确的位置索引index，在以下三个函数中都能顺利的找到目标对象进行操作
    //位置索引index可以取为对象写入的起始位置
    int write(T &t) {
        /* your code here */
        //file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
        file.seekp(0,std::ios::end);
        int index = file.tellp();//********************static_cast必要？？ */
        file.write(reinterpret_cast<char *>(&t), sizeofT);
        //file.close();
        return index;
    }

    //用t的值更新位置索引index对应的对象，保证调用的index都是由write函数产生//——————作用？****************
    void update(T &t, const int index) {
        /* your code here */
        //file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
        file.seekp(index,std::ios::beg);
        file.write(reinterpret_cast<char *>(&t), sizeofT);
        //file.close();
    }

    //读出位置索引index对应的T对象的值并赋值给t，保证调用的index都是由write函数产生
    void read(T &t, const int index) {
        /* your code here */
        //file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
        file.seekg(index,std::ios::beg);
        file.read(reinterpret_cast<char *>(&t), sizeofT);
        //file.close();
    }

    //删除位置索引index对应的对象(不涉及空间回收时，可忽略此函数)，保证调用的index都是由write函数产生
    void Delete(int index) {
        /* your code here */

    }
};


#endif //BPT_MEMORYRIVER_HPP

#include <filesystem>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>
#include <cstring>

//每一条：key-value
template <class Key, class Value>
struct Entry
{
    Key k;
    Value v;
    bool operator < (const Entry<Key, Value> &A) const
    {
        if(compare(A) == -1) return 1;
        return 0;
    }
    bool operator > (const Entry<Key, Value> &A) const
    {
        if(compare(A) == 1) return 1;
        return 0;
    }
    bool operator == (const Entry<Key, Value> &A) const
    {
        if(compare(A) == 0) return 1;
        return 0;
    }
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
        return 0;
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

template <class Key, class Value, int BLOCK_SIZE = 512, int MIN_VALUE = 0>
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
        FileRestoration(const std::string &headfile_name, const std::string &bodyfile_name) : headfile(headfile_name), bodyfile(bodyfile_name)//打开模板类型对应的文件，初始化head和cnt_block dir
        {
            // headfile(headfile_name);
            // bodyfile(bodyfile_name);
            std::error_code tmp;
            bool is_exist = std::filesystem::exists(headfile_name, tmp);//这里必须要在initialize之前！不然一定存在
            headfile.initialise(headfile_name);
            bodyfile.initialise(bodyfile_name);
            if(is_exist)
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
            while(cur != -1)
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
                Block_head<Key, Value> &curhead = dir[dir_index].h;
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
                if(curhead.cnt_entry > BLOCK_SIZE)
                {
                    split(dir_index, curbody);
                }
                else
                {
                    bodyfile.update(curbody, bodynumber(curhead.body_site));
                    headfile.update(curhead, headnumber(dir[dir_index].head_site));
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

        void delete_entry(Entry<Key, Value> cur)
        {
            int dir_index = binary_outsideblock(cur);
            if(dir_index == (int)dir.size()) return;
            Block_head<Key, Value> &curhead = dir[dir_index].h;
            Block_body<Key, Value> curbody;
            bodyfile.read(curbody, bodynumber(curhead.body_site));
            int body_index = binary_insideblock(curhead.cnt_entry, curbody, cur);
            if(body_index == curhead.cnt_entry) return;
            if((curbody.e[body_index] == cur) == 0) return;
            for(int i = body_index;  i < curhead.cnt_entry - 1; i++)
            {
                curbody.e[i] = curbody.e[i+1];
            }
            curhead.cnt_entry--;
            if(curhead.cnt_entry == 0)//目前只是从链上删掉，但是块本身没有删（编号目前不会被重复使用）———需不需要改动？***********
            {
                if(dir_index == 0)
                {
                    head = curhead.nxt;
                    headfile.write_info(head, 1);
                }
                else 
                {
                    Block_head<Key, Value> &prev = dir[dir_index - 1].h;
                    prev.nxt = curhead.nxt;
                    headfile.update(prev, headnumber(dir[dir_index - 1].head_site));
                }
                dir.erase(dir.begin() + dir_index);
            }
            else 
            {
                curhead.lst = curbody.e[curhead.cnt_entry - 1];
                bodyfile.update(curbody, bodynumber(curhead.body_site));
                headfile.update(curhead, headnumber(dir[dir_index].head_site));
            }
        }

        void find_entry(Key key)
        {
            Entry<Key, Value> cur = {key, MIN_VALUE};
            int dir_index = binary_outsideblock(cur);
            if(dir_index == (int)dir.size())
            {
                std::cout << "null\n"; return;
            }
            bool is_find = 0;
            for(int i = dir_index; i < (int)dir.size(); i++)
            {
                Block_body<Key, Value> curbody;
                Block_head<Key, Value> curhead = dir[i].h;
                bodyfile.read(curbody, bodynumber(curhead.body_site));
                for(int j = 0; j < curhead.cnt_entry; j++)
                {
                    if(curbody.e[j] < cur) continue;
                    if(curbody.e[j].k == cur.k)
                    {
                        is_find = 1;
                        //std::cout << "DEBUGING  "<<j<<std::endl;
                        std::cout << curbody.e[j].v << " ";
                    }
                    else if(curbody.e[j].k > cur.k)
                    {
                        if(!is_find)
                        {
                            std::cout << "null";
                        }
                        std::cout << "\n";
                        return;
                    }
                }
            }
            if(is_find) std::cout << "\n";
        }
    
        int addbody_in_file(Block_body<Key, Value> curbody)
        {
            int index = bodyfile.write(curbody);
            index -= (int)sizeof(int);
            index /= (int)sizeof(Block_body<Key, Value, BLOCK_SIZE>);
            return index;
        }
        int addhead_in_file(Block_head<Key, Value> curhead)
        {
            int index = headfile.write(curhead);
            index -= (int)sizeof(int);
            index /= (int)sizeof(Block_head<Key, Value>);
            return index;
        }
        void split(int dir_index, Block_body<Key, Value, BLOCK_SIZE> curbody)
        {
            Block_head<Key, Value> newhead, &curhead = dir[dir_index].h;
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
            bodyfile.update(curbody, bodynumber(curhead.body_site));//目前是使用cnt_entry来截断，但是文件中的内容不动，应该不会出问题？*************
            headfile.update(curhead, headnumber(dir[dir_index].head_site));
            dir.insert(dir.begin() + 1 + dir_index, Block_dirctory<Key, Value>{newhead, curhead.nxt});
        }
};

struct String_key
{
    char c[65];
    String_key()
    {
        c[0] = '\0';
    }
    String_key(const char* p)
    {
        std::strncpy(c,p,64);
        c[64] = '\0';//非常重要！************************ */
    }
    bool operator < (String_key A) const
    {
        return (strcmp(c,A.c) < 0);
    }
    bool operator == (String_key A) const
    {
        return (strcmp(c, A.c) == 0);
    }
    bool operator > (String_key A) const
    {
        return (strcmp(c, A.c) > 0);
    }
};

int main()
{
    int n;
    std::cin >> n;
    FileRestoration<String_key, int> f("headfile.txt", "bodyfile.txt");
    while(n--)
    {
        std::string op,index;
        int value;
        std::cin >> op >> index;
        if(op == "insert")
        {
            std::cin >> value;
            f.insert_entry(Entry<String_key, int>{String_key(index.c_str()), value});
        }
        else if(op == "delete")
        {
            std::cin >> value;
            f.delete_entry(Entry<String_key, int> {String_key(index.c_str()), value});
        }
        else if(op == "find")
        {
            f.find_entry(String_key(index.c_str()));
        }
    }
    return 0;
}