#ifndef BOOK_HPP
#define BOOK_HPP

#include "Account.hpp"
#include "FileRestoration.hpp"
#include "system.hpp"
#include <string>

struct Bookinfo
{
    Stringc<60> bookname;
    Stringc<60> author;
    Stringc<60> keyword;
    double price = 0;
    int storage = 0;

    bool operator < (const Bookinfo& A) const
    {
        if(bookname < A.bookname) return 1;
        if(bookname > A.bookname) return 0;
        if(author < A.author) return 1;
        if(author > A.author) return 0;
        if(keyword < A.keyword) return 1;
        if(keyword > A.keyword) return 0;
        if(price < A.price) return 1;
        if(price > A.price) return 0;
        return storage < A.storage;
    }

    bool operator == (const Bookinfo& A) const
    {
        if(bookname == A.bookname && author == A.author && keyword == A.keyword
            && price == A.price && storage == A.storage) return 1;
        return 0;
    }

    bool operator > (const Bookinfo& A) const
    {
        return A < *this;
    }
};

class Book
{
    private:
        FileRestoration<Stringc<20>, Bookinfo> booklists;
        FileRestoration<Stringc<60>, Stringc<20> > namelists;
        FileRestoration<Stringc<60>, Stringc<20> > authorlists;
        FileRestoration<Stringc<60>, Stringc<20> > keywordlists;
    public:
        Book():booklists("Book_bookfile_head.txt", "Book_bookfile_body.txt"), namelists("Book_namefile_head.txt", "Book_namefile_body.txt"), 
                            authorlists("Book_authorfile_head.txt", "Book_authorfile_body.txt"), keywordlists("Book_kerwordfile_head.txt", "Book_keywordfile_body.txt")
                            {}
        bool is_exist(const char* ISBN)
        {
            std::vector<Bookinfo> tmp;
            if(booklists.find_entry(Stringc<20>(ISBN), tmp)) return 1;
            return 0;
        }
        bool find_using_ISBN(const char* ISBN, Bookinfo& result)
        {
            std::vector<Bookinfo> res;
            bool bo = booklists.find_entry(Stringc<20>(ISBN), res);
            if(bo == 0) return 0;
            result = res[0];
            return 1;
        }
        void add(const char* ISBN, const Bookinfo& info)
        {
            booklists.insert_entry(Entry<Stringc<20>, Bookinfo>{Stringc<20>(ISBN), info});
        }
        void modify_booklists_only(const char* ISBN, const Bookinfo& info)//关乎buy和import（仅和数量有关的）
        {
            booklists.update_entry(Stringc<20>(ISBN), info);
        }
        void modify_elselists_included(const char* ISBN, const Bookinfo& info, const char* new_ISBN, const Bookinfo& new_info)
        {
            if(std::strcmp(ISBN, new_ISBN) == 0)//不能直接ISBN == new_ISBN（因为这样是比较指针）*************
            {
                booklists.update_entry(ISBN, new_info);
            }
            else {
                booklists.delete_entry(Entry<Stringc<20>, Bookinfo>{ISBN, info});
                booklists.insert_entry(Entry<Stringc<20>, Bookinfo>{new_ISBN, new_info});
            }
            else_modify(info, new_info, ISBN, new_ISBN);
        }
        void query_using_name(const Stringc<60>& name, std::vector<Stringc<20>> &res)
        {
            namelists.find_entry(name, res);
        }
        void query_using_author(const Stringc<60>& author, std::vector<Stringc<20>> &res)
        {
            authorlists.find_entry(author, res);
        }
        void query_using_keyword(const Stringc<60>& keyword, std::vector<Stringc<20>> &res)
        {
            keywordlists.find_entry(keyword, res);
        }
        int count()
        {
            return booklists.count();
        }
        void query_nth(int i, Stringc<20>& ISBN, Bookinfo& info)
        {
            booklists.query_nth(i, ISBN, info);
        }


        void else_modify(const Bookinfo& prev_info, const Bookinfo& new_info, const Stringc<20>& prev_ISBN, const Stringc<20>& new_ISBN)
        {
            name_author_modify(namelists, prev_info.bookname, new_info.bookname, prev_ISBN, new_ISBN);
            name_author_modify(authorlists, prev_info.author, new_info.author, prev_ISBN, new_ISBN);
            keywords_modify(prev_info.keyword, new_info.keyword, prev_ISBN, new_ISBN);
        }

        void name_author_modify(FileRestoration<Stringc<60>, Stringc<20> >& file, const Stringc<60>& prev_val, const Stringc<60>& new_val, 
            const Stringc<20>& prev_ISBN, const Stringc<20>& new_ISBN)
        {
            if(prev_val.c[0] != '\0') file.delete_entry(Entry<Stringc<60>, Stringc<20>>{prev_val, prev_ISBN});
            if(new_val.c[0] != '\0') file.insert_entry(Entry<Stringc<60>, Stringc<20>>{new_val, new_ISBN});
        }

        void keywords_modify(const Stringc<60> prev_keyword, const Stringc<60> new_keyword,
            const Stringc<20>& prev_ISBN, const Stringc<20>& new_ISBN)//fstream不能拷贝，所以file必须要传递引用
        {
            if(prev_keyword.c[0] != '\0')
            {
                std::string cur;
                for(int i = 0; i <= 60; i++)
                {
                    if(prev_keyword.c[i] == '\0')
                    {
                        if(!cur.empty())
                        {
                            keywordlists.delete_entry(Entry<Stringc<60>, Stringc<20>>{Stringc<60>(cur.c_str()), prev_ISBN});
                        }
                        break;
                    }
                    if(prev_keyword.c[i] == '|')
                    {
                        keywordlists.delete_entry(Entry<Stringc<60>, Stringc<20>>{Stringc<60>(cur.c_str()), prev_ISBN});
                        cur.clear();
                    }
                    else {
                        cur += prev_keyword.c[i];
                    }
                }
            }
            if(new_keyword.c[0] == '\0') return;
            std::string cur;
            for(int i = 0; i <= 60;i ++)
            {
                if(new_keyword.c[i] == '\0')
                {
                    if(!cur.empty())
                    {
                        keywordlists.insert_entry(Entry<Stringc<60>, Stringc<20>>{Stringc<60>(cur.c_str()), new_ISBN});
                    }
                    break;
                }
                if(new_keyword.c[i] == '|')
                {
                    keywordlists.insert_entry(Entry<Stringc<60>, Stringc<20>>{Stringc<60>(cur.c_str()), new_ISBN});
                    cur.clear();
                }
                else {
                    cur += new_keyword.c[i];
                }
            }
        }
};

extern Book books;

void Book_print(const char* ISBN, const Bookinfo& info)
{
    std::printf("%s\t%s\t%s\t%s\t%.2f\t%d\n",ISBN, info.bookname.c, info.author.c, info.keyword.c, info.price, info.storage);
}

//0 ISBN; 1 name; 2 author; 3 keyword; 4 price(仅用在modify里面，show不行)
int judge_info_type(const std::string& s)
{
    if(s.substr(0,6) == "-ISBN=") return 0;
    if(s.substr(0,6) == "-name=") return 1;
    if(s.substr(0,8) == "-author=") return 2;
    if(s.substr(0,9) == "-keyword=") return 3;
    if(s.substr(0,7) == "-price=") return 4;
    return -1;
}

void Book_show(const std::vector<std::string>& in)
{
    if(in.size() > 2) 
    {
        if(is_WA_test) std::abort();
        fail();
    }
    if(in.size() == 1)
    {
        int cnt_book = books.count();
        if(cnt_book == 0)
        {
            std::printf("\n");
            return;
        }
        for(int i = 0; i < cnt_book; i++)
        {
            Stringc<20> cur_ISBN;
            Bookinfo cur_info;
            books.query_nth(i, cur_ISBN, cur_info);
            Book_print(cur_ISBN.c, cur_info);
        }
        return;
    }

    int in_type = judge_info_type(in[1]);
    if(in_type == 0)//ISBN
    {
        std::string ISBN = in[1].substr(6);
        if(ISBN.empty()||!valid_ISBN(ISBN))
        {
            if(is_WA_test) std::abort();
            fail();
        }
        Bookinfo cur;
        if(books.find_using_ISBN(ISBN.c_str(), cur)==0)
        {
            std::printf("\n"); return;
        }
        Book_print(ISBN.c_str(), cur);
        return;
    }
    if(in_type == 1)
    {
        std::string name = in[1].substr(6);
        if(name.empty() || !valid_bookname_author_keyword(name))
        {
            if(is_WA_test) std::abort();
            fail();
        }
        std::vector<Stringc<20>> ISBN;
        books.query_using_name(Stringc<60>(name.c_str()), ISBN);
        if(ISBN.empty())
        {
            std::printf("\n");
            return;
        }
        for(int i = 0; i < ISBN.size(); i++)
        {
            Bookinfo cur;
            books.find_using_ISBN(ISBN[i].c, cur);
            Book_print(ISBN[i].c, cur);
        }
        return;
    }
    if(in_type == 2)
    {
        std::string author = in[1].substr(8);
        if(author.empty() || !valid_bookname_author_keyword(author))
        {
            if(is_WA_test) std::abort();
            fail();
        }
        std::vector<Stringc<20>> ISBN;
        books.query_using_author(Stringc<60>(author.c_str()), ISBN);
        if(ISBN.empty())
        {
            std::printf("\n");
            return;
        }
        for(int i = 0; i < ISBN.size(); i++)
        {
            Bookinfo cur;
            books.find_using_ISBN(ISBN[i].c, cur);
            Book_print(ISBN[i].c, cur);
        }
        return;
    }
    if(in_type == 3)
    {
        std::string keyword = in[1].substr(9);
        if(keyword.empty() || !valid_bookname_author_keyword(keyword))
        {
            if(is_WA_test) std::abort();
            fail();
        }
        if(keyword.find('|') != std::string::npos)
        {
            if(is_WA_test) std::abort();
            fail();
        }
        std::vector<Stringc<20>> ISBN;
        books.query_using_keyword(Stringc<60>{keyword.c_str()}, ISBN);
        if(ISBN.empty())
        {
            std::printf("\n");
            return;
        }
        for(int i = 0; i < ISBN.size(); i++)
        {
            Bookinfo cur;
            books.find_using_ISBN(ISBN[i].c, cur);
            Book_print(ISBN[i].c, cur);
        }
        return;
    }
    if(is_WA_test) std::abort();
    fail();
}

double Book_buy(const std::vector<std::string>& in)
{
    if(in.size() != 3) fail();
    if(!valid_ISBN(in[1])) fail();
    int quantity = trans_to_int(in[2]);
    if(quantity <= 0) fail();
    Bookinfo info;
    if(!books.find_using_ISBN(in[1].c_str(), info)) fail();
    if(info.storage < quantity) fail();
    double price = info.price * quantity;
    info.storage -= quantity;
    books.modify_booklists_only(in[1].c_str(), info);
    std::printf("%.2f\n", price);
    return price;
}

void Book_select(const std::vector<std::string>& in)
{
    if(in.size() != 2) fail();
    if(!valid_ISBN(in[1])) fail();
    Bookinfo info;
    if(!books.find_using_ISBN(in[1].c_str(), info))
    {
        books.add(in[1].c_str(), info);
    }
    stackaccount& cur = stack.current_account();
    cur.is_selected = 1;
    cur.book_selected.init(in[1].c_str());
}

void Book_modify(const std::vector<std::string>& in)
{
    //std::abort();
    if(in.size() < 2) fail();
    stackaccount& cur = stack.current_account();
    if(!cur.is_selected) fail();
    Bookinfo info;
    if(!books.find_using_ISBN(cur.book_selected.c, info)) fail();
    Bookinfo prev = info;
    bool have_type[5] = {};//0 ISBN; 1 name; 2 author; 3 keyword; 4 price——*********一定要初始化
    Stringc<20> ISBN;
    //Stringc<60> name, author, keyword;
    //double price;

    for(int i = 1; i < in.size(); i++)
    {
        int in_type = judge_info_type(in[i]);
        if(in_type < 0) fail();
        if(have_type[in_type]) fail();
        have_type[in_type] = 1;
        if(in_type == 0)
        {
            std::string cur_ISBN = in[i].substr(6);
            if(cur_ISBN.empty() || !valid_ISBN(cur_ISBN)) fail();
            ISBN = Stringc<20>(cur_ISBN.c_str());
            if(ISBN == cur.book_selected) fail();
            if(books.is_exist(ISBN.c)) fail();
            continue;
        }
        if(in_type == 1)
        {
            std::string cur_name = in[i].substr(6);
            if(cur_name.empty() || !valid_bookname_author_keyword(cur_name)) fail();
            info.bookname = Stringc<60>(cur_name.c_str());
            continue;
        }
        if(in_type == 2)
        {
            std::string cur_author = in[i].substr(8);
            if(cur_author.empty() || !valid_bookname_author_keyword(cur_author)) fail();
            info.author = Stringc<60>(cur_author.c_str());
            continue;
        }
        if(in_type == 3)
        {
            std::string cur_keyword = in[i].substr(9);
            if(cur_keyword.empty() || !valid_bookname_author_keyword(cur_keyword)) fail();
            if(!valid_many_keyword(cur_keyword)) fail();
            info.keyword = Stringc<60>(cur_keyword.c_str());
            continue;
        }
        if(in_type == 4)
        {
            std::string cur_price = in[i].substr(7);
            if(cur_price.empty() || !valid_price_totalcost(cur_price)) fail();
            info.price = trans_to_double(cur_price);
            continue;
        }
        fail();
    }
    if(have_type[0] == 0) ISBN = cur.book_selected; 
    books.modify_elselists_included(cur.book_selected.c, prev, ISBN.c, info);
    if(have_type[0])
    {
        //std::abort();
        stack.update_selected(cur.book_selected.c, ISBN.c);
    }
}

double Book_import(const std::vector<std::string>& in)
{
    if(in.size() != 3) fail();
    stackaccount& cur = stack.current_account();
    if(!cur.is_selected) fail();
    int quantity = trans_to_int(in[1]);
    if(quantity <= 0) fail();
    if(!valid_price_totalcost(in[2])) fail();
    double totalcost = trans_to_double(in[2]);
    if(totalcost <= 0) fail();
    Bookinfo info;
    if(!books.find_using_ISBN(cur.book_selected.c, info)) fail();
    if(quantity > 2147483647 - info.storage) fail();
    info.storage += quantity;
    books.modify_booklists_only(cur.book_selected.c, info);
    return totalcost;
}

#endif
