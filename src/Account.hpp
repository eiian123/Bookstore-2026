#ifndef ACCOUNT_HPP
#define ACCOUNT_HPP

#include "FileRestoration.hpp"
#include "system.hpp"
#include <vector>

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
};
class Account
{
    private:
        FileRestoration<Stringc<30>, Userinfo> accountlists;//ID->Useinfo
    public:
        Account()
        {

        }

        bool is_exist(const char* UserID);//用在登录（在LoginStack中）、注册、修改密码、创建账户删除账户
        bool find(const char* UserID, Userinfo& result);

        void add_account(const char* UserID, const Userinfo& user);
        void change_password(const char* UserID, const char* newpassword);
        void delete_account(const char* UserID);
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
        LoginStack()
        {

        }
        void push(const char* UserID, int privilege);
        void pop();
        stackaccount current_account();
};

void account_su();

void account_logout();

void account_register();

void account_password_change();

void account_add();

void account_delete();

#endif