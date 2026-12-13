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