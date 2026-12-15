#ifndef LOG_HPP
#define LOG_HPP

#include "MemoryRiver_formal.hpp"
#include "system.hpp"
#include "FileRestoration.hpp"

struct dealinfo //指一个交易
{
    double income;
    double outcome;
};

class finance_FileRestoration
{
    private:
        MemoryRiver<dealinfo, 1> financefile;
    
    public:

}

#endif