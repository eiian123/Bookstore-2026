#ifndef SYSTEM_HPP
#define SYSTEM_HPP

#include <cstring>
#include <string>

template<int LENGTH>
struct Stringc
{
    char c[LENGTH + 1];

    Stringc()
    {
        c[0] = '\0';
    }
    Stringc(const std::string& s)
    {
        const char* p = s.c_str();
        std::strncpy(c, p, LENGTH);
        c[LENGTH] = 0;
    }

    bool operator < (const Stringc& A) const 
    { 
        return (std::strcmp(c, A.c) < 0);
    }
    bool operator > (const Stringc& A) const 
    { 
        return (std::strcmp(c, A.c) > 0);
    }
    bool operator == (const Stringc& A) const 
    { 
        return (std::strcmp(c, A.c) == 0);
    }
    bool operator != (const Stringc& A) const 
    { 
        return !(*this == A);
    }
};

bool is_legal();

#endif