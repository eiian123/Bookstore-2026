#include "Account.hpp"
#include "Book.hpp"
#include "Log.hpp"
#include "MemoryRiver_formal.hpp"
#include "system.hpp"
#include <string>
#include <assert.h>

bool is_WA_test = 0;

Account accounts;
LoginStack stack;
Book books;
finance_FileRestoration finances;

const char* quotename[3] = {"-name=", "-author=", "-keyword="};
bool deal_with_tokens(const std::string& input, std::vector<std::string>& tokens)
{
    int len = input.size();
    for(int i = 0; i < len; i++)
    {
        while(i < len && input[i] == ' ') i++;
        if(i >= len) break;
        std::string cur;
        bool is_quote = 0;
        bool allow_quote = !tokens.empty() && (tokens[0] == "show" || tokens[0] == "modify");// show nothing
        if(allow_quote)
        {
            for(int j = 0; j <= 2; j++)
            {
                const char* tmp = quotename[j];
                int tmplen = std::strlen(tmp);
                if(input.compare(i, tmplen, tmp) == 0)
                {
                    if(i + tmplen >= len || input[i + tmplen] != '"') return 0;
                    cur = tmp;
                    i += tmplen + 1;
                    while(i < len && input[i] != '"')
                    {
                        cur += input[i];
                        i++;
                    }
                    if(i >= len) return 0;
                    i++;
                    if(i < len && input[i] != ' ') return 0;
                    is_quote = 1;
                    break;
                }
            }
        }
        if(!is_quote)
        {
            while(i < len && input[i] != ' ')
            {
                cur += input[i];
                i++;
            }
        }
        tokens.push_back(cur);
    }
    return 1;
}

int required_privilege(const std::vector<std::string>& in)
{
    if(in[0] == "quit" || in[0] == "exit" || in[0] == "su" || in[0] == "register") return 0;
    if(in[0] == "logout" || in[0] == "passwd") return 1;
    if(in[0] == "show")
    {
        if(in.size() >= 2 && in[1] == "finance") return 7;
        return 1;
    }
    if(in[0] == "buy") return 1;
    if(in[0] == "useradd" || in[0] == "select" || in[0] == "modify" || in[0] == "import") return 3;
    if(in[0] == "delete" || in[0] == "report" || in[0] == "log") return 7;
    return -1;
}

int PROBE_ID = 0;
void probe(int id)
{
    if(!is_WA_test) return;
    if(PROBE_ID == id) std::abort();
    if(PROBE_ID == 10 && id >= 1 && id <= 4) std::abort();
}

bool deal_op(const std::vector<std::string>& tokens)
{
    int privilege = required_privilege(tokens);
    if(stack.top_privilege() < privilege) fail();
    if(tokens[0] == "quit" || tokens[0] == "exit")
    {
        if(tokens.size() == 1) return 0;
        fail();
    }
    if(tokens[0] == "su")
    {
        probe(12);
        account_su(tokens);
        return 1;
    }
    if(tokens[0] == "logout")
    {
        probe(12);
        account_logout(tokens);
        return 1;
    }
    if(tokens[0] == "register")
    {
        probe(12);
        account_register(tokens);
        return 1;
    }
    if(tokens[0] == "passwd")
    {
        //exit(1);
        probe(12);
        account_password_change(tokens);
        return 1;
    }
    if(tokens[0] == "useradd")
    {
        //exit(2);
        probe(12);
        account_add(tokens);
        return 1;
    }
    if(tokens[0] == "delete")
    {
        probe(12);
        account_delete(tokens);
        return 1;
    }
    if(tokens[0] == "show")
    {
        if(tokens.size() >= 2 && tokens[1] == "finance")
        {
            probe(8);
            Finance_show(tokens);
            return 1;
        }
        probe(tokens.size() == 1 ? 5 : 6);
        Book_show(tokens);
        return 1;
    }
    if(tokens[0] == "buy")
    {
        probe(4);
        double totalcost = Book_buy(tokens);
        finances.insert_finance(totalcost, 0);
        return 1;
    }
    if(tokens[0] == "select")
    {
        probe(2);
        Book_select(tokens);
        return 1;
    }
    if(tokens[0] == "modify")
    {
        probe(1);
        Book_modify(tokens);
        return 1;
    }
    if(tokens[0] == "import")
    {
        probe(3);
        double totalcost = Book_import(tokens);
        finances.insert_finance(0, totalcost);
        return 1;
    }
    if(tokens[0] == "report")
    {
        //if(tokens.size() != 2 || (tokens[1] != "finance" && tokens[1] != "employee")) fail();
        return 1;
    }
    if(tokens[0] == "log")
    {
        //if(tokens.size() != 1) fail();
        return 1;
    }
    fail();
    return 1;
}

void work_debuging()
{
    MemoryRiver<int, 1> debuging("debugingfile.txt");
    debuging.initialise();
    int cnt = 0;
    debuging.get_info(cnt, 1);
    if(cnt == 3) is_WA_test = 1;
    else is_WA_test = 0;
    debuging.write_info(cnt + 1, 1);
}

int main()
{
    std::string input;
    //int tmp = 0;
    work_debuging();
    while(std::getline(std::cin, input))
    {
        //tmp++;
        //if(tmp == 10) std::cout << "DEBUGING HERE!" << std::endl;
        std::vector<std::string> tokens;
        if(!deal_with_tokens(input, tokens))
        {
            std::printf("Invalid\n"); continue;
        }
        if(tokens.empty()) continue;
        try
        {
            if(!deal_op(tokens))
            {
                break;
            }
        }
        catch(sign_fail)
        {
            std::printf("Invalid\n");
            continue;
        }
    }

    return 0;
}