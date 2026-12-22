#ifndef SYSTEM_HPP
#define SYSTEM_HPP

#include <cstring>
#include <string>
#include <vector>
#include <algorithm>

extern bool is_WA_test;
extern int PROBE_ID;
void probe(int id);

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
        c[LENGTH] = '\0';
    }
    Stringc(const char* p)
    {
        std::strncpy(c,p,LENGTH);
        c[LENGTH] = '\0';
    }

    void init(const char* p)
    {
        std::strncpy(c,p,LENGTH);
        c[LENGTH] = '\0';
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

struct sign_fail {};
inline void fail()
{
    throw sign_fail{};
}

bool is_legal_digit(char c)
{
    return c >= '0' && c <= '9';
}

bool is_legal_character(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool is_legal_ASCII(char c)
{
    return c >= 0x21 && c <= 0x7E;
}

bool valid_userid_password(const std::string& s)
{
    if(s.size() > 30) return 0;
    for(int i = 0; i < s.size(); i++)
    {
        if((!is_legal_character(s[i]))&&(!is_legal_digit(s[i]))&&(s[i] != '_'))
        {
            return 0;
        }
    }
    return 1;
}

bool valid_username(const std::string& s)
{
    if(s.size() > 30) return 0;
    for(int i = 0;i < s.size(); i++)
    {
        if(!is_legal_ASCII(s[i])) return 0;
    }
    return 1;
}

bool valid_ISBN(const std::string& s)
{
    if(s.size() > 20) return 0;
    for(int i = 0; i < s.size(); i++)
    {
        if(!is_legal_ASCII(s[i])) return 0;
    }
    return 1;
}

bool valid_bookname_author_keyword(const std::string& s)
{
    if(s.size() > 60) return 0;
    for(int i = 0; i < s.size(); i++)
    {
        if(!is_legal_ASCII(s[i])) return 0;
        //if(s[i] < 0x20 || s[i] > 0x7E || s[i] == '"') return 0;
        if(s[i] == '"') return 0;
    }
    return 1;
}

bool valid_many_keyword(const std::string& s)
{
    if(s.size() > 60) return 0;
    std::string cur_keyword;
    std::vector<std::string> segs;
    for(int i = 0; i < s.size(); i++)
    {
        if(s[i] == '|')
        {
            if(cur_keyword.empty()) return 0;
            segs.push_back(cur_keyword);
            cur_keyword.clear();
        }
        else {
            cur_keyword += s[i];
        }
    }
    if(cur_keyword.empty()) return 0;
    segs.push_back(cur_keyword);
    std::sort(segs.begin(), segs.end());
    for(int i = 1; i < segs.size(); i++)
    {
        if(segs[i] == segs[i - 1]) return 0;
    }
    return 1;
}

int trans_to_int(const std::string& s)
{
    if(s.size() > 10) return -1;
    //if(s.size() > 1 && s[0] == '0') return -1;//前导零判断***************
    long long sum = 0;
    for(int i = 0; i < s.size(); i++)
    {   
        if(!is_legal_digit(s[i])) return -1;
        sum *= 1ll*10;
        sum += 1ll * s[i] - '0';
    }
    if(sum > 2147483647) fail();
    return sum;
}

bool valid_price_totalcost(const std::string& s)
{
    if(s.size() > 13) return 0;
    //if(s.size() >= 2 && (s[0] == '0' &&(s[1] != '.'))) return 0;
    int dot_count = 0, digit_count = 0, postdot_count = 0;
    for(int i = 0; i < s.size(); i++)
    {
        if(s[i] == '.')
        {
            if(digit_count == 0) return 0;
            dot_count++;
            if(dot_count >= 2) return 0;
            continue;
        }
        if(!is_legal_digit(s[i])) return 0;
        digit_count++;
        if(dot_count) postdot_count++;
        if(postdot_count >= 3) return 0;
    }
    if(dot_count && postdot_count == 0) return 0;
    return digit_count > 0;
}

double trans_to_double(const std::string& s)
{
    double sum = 0;
    bool is_dot = 0;
    double tmp = 0.1;
    for(int i = 0; i < s.size(); i++)
    {  
        if(s[i] == '.')
        {
            is_dot = 1;
            continue;
        }
        if(!is_dot)
        {
            sum = sum * 10;
            sum += s[i] - '0';
        }
        else {
            sum += tmp * (s[i] - '0');
            tmp *= 0.1;
        }
    }
    return sum;
}


#endif