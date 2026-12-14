#include "FileRestoration.hpp"
#include <iostream>
#include <string>
#include <cstring>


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