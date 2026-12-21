#ifndef LOG_HPP
#define LOG_HPP

#include "MemoryRiver_formal.hpp"
#include "system.hpp"
#include "FileRestoration.hpp"
#include <cstdlib>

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
        finance_FileRestoration()
        {
            financefile.initialise("Log_financefile.txt");
        }

        void insert_finance(double income, double outcome)
        {
            dealinfo cur{income, outcome};
            financefile.write(cur);
            int cnt = 0;
            financefile.get_info(cnt, 1);
            financefile.write_info(cnt + 1, 1);
        }

        bool sum_finance(int n, double& tot_income, double& tot_outcome)
        {
            //std::abort();————没被RE掉，说明和Log无关****************************8
            int cnt = 0;
            financefile.get_info(cnt, 1);
            if(cnt < n) return 0;
            tot_income = tot_outcome = 0;
            for(int i = cnt - n; i < cnt; i++)
            {
                dealinfo cur;
                financefile.read(cur, (int)sizeof(int) + i * (int)sizeof(dealinfo));
                tot_income += cur.income;
                tot_outcome += cur.outcome;
            }
            return 1;
        }

        int get_tot_cnt()
        {
            int totcnt = 0;
            financefile.get_info(totcnt, 1);
            return totcnt;
        }

};

extern finance_FileRestoration finances;

void Finance_show(const std::vector<std::string>& in)
{
    //std::abort();——也无关
    if(in.size() != 2 && in.size() != 3) fail();
    int cnt = finances.get_tot_cnt();
    if(in.size() == 3)
    {
        cnt = trans_to_int(in[2]);
        if(cnt < 0) fail();
        if(cnt == 0)
        {
            std::printf("\n");
            return;
        }
    }
    double tot_income, tot_outcome;
    if(!finances.sum_finance(cnt, tot_income, tot_outcome)) fail();
    std::printf("+ %.2f - %.2f\n", tot_income, tot_outcome);
}

#endif