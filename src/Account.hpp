#ifndef ACCOUNT_HPP
#define ACCOUNT_HPP

#include "FileRestoration.hpp"
#include "system.hpp"
#include <vector>
#include <cstdlib>
#include <assert.h>

struct Userinfo
{
    int privilege = 0;
    Stringc<30> username;
    Stringc<30> password;

    bool operator < (const Userinfo& A) const
    {
        if(username < A.username) return 1;
        if(username > A.username) return 0;
        if(privilege < A.privilege) return 1;
        if(privilege > A.privilege) return 0;
        if(password < A.password) return 1;
        return 0;
    }
    bool operator == (const Userinfo& A) const
    {
        if(username == A.username && password == A.password && privilege == A.privilege) return 1;
        return 0;
    }
    bool operator > (const Userinfo& A) const{
        return A < *this;
    }
};
class Account
{
    private:
        FileRestoration<Stringc<30>, Userinfo> accountlists;//ID->Useinfo
    public:
        Account() : accountlists("Accountfile_head.txt", "Accountfile_body.txt")
        {
            //Userinfo root;
            std::vector<Userinfo> res;
            if(!accountlists.find_entry(Stringc<30>("root"), res))
            {
                Userinfo info;
                info.password.init("sjtu");
                info.privilege = 7;
                accountlists.insert_entry(Entry<Stringc<30>, Userinfo>{Stringc<30>("root"), info});
            }
        }

        bool is_exist(const char* UserID)//用在登录（在LoginStack中）、注册、修改密码、创建账户删除账户
        {
            std::vector<Userinfo> res;
            return accountlists.find_entry(Stringc<30>(UserID), res);
        }
        bool find(const char* UserID, Userinfo& result)
        {
            std::vector<Userinfo> res;
            bool bo = accountlists.find_entry(Stringc<30>(UserID), res);
            if(!bo) return 0;
            result = res[0];//如果不判断bo = 0这里会RE********************************************
            return 1;
        }

        void add_account(const char* UserID, const Userinfo& user)
        {
            accountlists.insert_entry(Entry<Stringc<30>, Userinfo> {Stringc<30>(UserID), user});
        }
        void change_password(const char* UserID, const char* newpassword)
        {
            Userinfo cur;
            std::vector<Userinfo> res;
            accountlists.find_entry(Stringc<30>(UserID), res);
            cur = res[0];
            cur.password.init(newpassword);
            accountlists.update_entry(Stringc<30>(UserID), cur);
        }
        void delete_account(const char* UserID, const Userinfo& cur)//因为判断UserID存不存在是在下面的函数里面，那时候已经需要取搜索一下，这里就最好不要再find了，所以要把Userinfo内容传进来
        {
            accountlists.delete_entry(Entry<Stringc<30>, Userinfo> {UserID, cur});
        }
};

struct stackaccount
{
    Stringc<30> UserID;
    int privilege = 0;
    bool is_selected = 0;
    Stringc<20> book_selected;
};
class LoginStack
{
    private:
        std::vector<stackaccount> st;
    public:
        void push(const char* UserID, int privilege)
        {
            stackaccount cur;
            cur.UserID = Stringc<30>(UserID);
            cur.privilege = privilege;
            cur.is_selected = 0;
            st.push_back(cur);
        }
        void pop()
        {
            st.pop_back();
        }
        stackaccount& current_account()//这里需要引用吗？*************************——需要，因为Book里面select后与stackaccount绑定，需要直接能绑定到这个stackaccount上
        {
            return st.back();
        }
        bool empty()
        {
            return st.empty();
        }
        int top_privilege()
        {
            if(st.empty()) return 0;
            return st.back().privilege;
        }
        const char* top_user()
        {
            if(st.empty()) return 0;
            return st.back().UserID.c;
        }
        bool is_in_stack(const char* UserID)//被删除账户调用
        {
            Stringc<30> curid(UserID);
            for(int i = 0; i < st.size(); i++)
            {
                if(st[i].UserID == curid) return 1;
            }
            return 0;
        }
        void update_selected(const char* prev_ISBN, const char* new_ISBN)
        {
            Stringc<20> prev_id(prev_ISBN);
            for(int i = 0; i < st.size(); i++)
            {
                if(st[i].is_selected && st[i].book_selected == prev_id)
                {
                    st[i].book_selected.init(new_ISBN);
                }
            }
        }
};

extern Account accounts;
extern LoginStack stack;

void account_su(const std::vector<std::string>& in)
{
    if(in.size() != 2 && in.size() != 3) fail();
    if(!valid_userid_password(in[1])) fail();
    Userinfo cur;
    if(!accounts.find(in[1].c_str(), cur)) fail();
    if(in.size() == 2)
    {
        if(stack.top_privilege() <= cur.privilege) fail();
    }
    else
    {
        if(std::strcmp(in[2].c_str(), cur.password.c) != 0) fail(); 
    }
    stack.push(in[1].c_str(), cur.privilege);
}

void account_logout(const std::vector<std::string>& in)//这里也必须要传入！！因为可能logout后面输入更多不需要的东西****************
{
    if(in.size() != 1) fail();
    if(stack.empty()) fail();
    if(stack.top_privilege() < 1) fail();
    stack.pop();
}

void account_register(const std::vector<std::string>& in)
{
    //if(in.size() < 4) fail();//需要注意的——空格也是ASCII字符(所以username可能包含空格)****************************——不对，不能有空格
    if(in.size() != 4) fail();
    if(!valid_userid_password(in[1]) || !valid_userid_password(in[2])) fail();
    std::string username = in[3];
    // for(int i = 3; i < in.size(); i++)
    // {
    //     if(i != 3) username += " ";
    //     username += in[i];
    // }
    if(!valid_username(username)) fail();
    //if(!valid_username(in[3])) fail();
    if(accounts.is_exist(in[1].c_str())) fail();
    accounts.add_account(in[1].c_str(), Userinfo{1, Stringc<30>(username), Stringc<30>(in[2])});
}

void account_password_change(const std::vector<std::string>& in)//*********NO
{
    // if(is_WA_test)
    // {
    //     std::abort();
    // }
    //std::abort();
    if(in.size() != 4 && in.size() != 3) fail();
    if(!valid_userid_password(in[1]) || !valid_userid_password(in.back())) fail();
    Userinfo cur;
    if(accounts.find(in[1].c_str(), cur) == 0) fail();
    if(in.size() == 4)
    {
        if(std::strcmp(cur.password.c, in[2].c_str()) != 0) fail();
    }
    else
    {
        if(stack.top_privilege() != 7) fail();
    }
    accounts.change_password(in[1].c_str(), in.back().c_str());
}

void account_add(const std::vector<std::string>& in)
{
    //if(in.size() < 5) fail();
    //assert(false);
    if(in.size() != 5) fail();
    if(!valid_userid_password(in[1]) || !valid_userid_password(in[2])) fail();
    if(in[3].size() != 1) fail();
    int cur_priv = in[3][0] - '0';
    if(cur_priv != 1 && cur_priv != 3 && cur_priv != 7) fail();
    if(cur_priv >= stack.top_privilege()) fail();

    std::string username = in[4];
    // for(int i = 4; i < in.size(); i++)
    // {
    //     if(i != 4) username += " ";
    //     username += in[i];
    // }
    if(!valid_username(username)) fail();
    if(accounts.is_exist(in[1].c_str())) fail();

    accounts.add_account(in[1].c_str(), Userinfo{cur_priv, username.c_str(), in[2].c_str()});
}

void account_delete(const std::vector<std::string>& in)
{
    if(in.size() != 2) fail();
    if(!valid_userid_password(in[1])) fail();
    Userinfo cur;
    if(!accounts.find(in[1].c_str(), cur)) fail();
    if(stack.is_in_stack(in[1].c_str())) fail();
    accounts.delete_account(in[1].c_str(), cur);
}

#endif