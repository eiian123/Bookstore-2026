#ifndef BOOK_HPP
#define BOOK_HPP

#include "FileRestoration.hpp"
#include "system.hpp"

struct Bookinfo
{
    Stringc<60> bookname;
    Stringc<60> author;
    Stringc<60> keyword;
    double price;
    int storage;

    bool operator < (const Bookinfo& A) const;

    bool operator == (const Bookinfo& A) const;

};

class Book
{
    private:
        FileRestoration<Stringc<20>, Bookinfo> booklists;
    public:
        bool is_exist(const char* ISBN);
        bool find(const Bookinfo& info, Bookinfo& result);

        void add(const char* ISBN, const Bookinfo& info);
        bool buy(const char* ISBN, int quantity);
        void modify(const char* ISBN, const Bookinfo& newinfo);
};

void Book_show();

void Book_buy();

void Book_select();

void Book_modify();

void Book_import();//进货

#endif
