#include "errors.hpp"
#include "menu.hpp"
#include <iostream>
#include <iterator>
#include <new>
#include <ostream>
#include <stdexcept>

int main() {
    Table::ResTable table{};
    opFuncTable menu[] = {
        opTableExit,
        opTableAddRes,
        opTableDelRes,
        opTableOutput,
        opTableInput,
        opTableGetRes,
        opTableGetStatus,
        opTableGetProfit,
        opTableResRename,
        opTableResIncrease
    };
    uint op{};
    do {
        try {
            printMenu();  
            while (!getValue(op, "enter the option"));
            if (op >= static_cast<uint>(std::size(menu))) {
                std::cout << "incorrect value for option\n";
                continue;
            }
            if (op == 0) {
                std::cout << "goodbye\n";
                break;
            }
            menu[op](table);   
        } catch (const exit_request &e) {
            std::cout << e.what() << std::endl;
            return 0;
        } catch (const stream_error &e) {
            std::cout << e.what() << std::endl;
            return 1;
        } catch (const std::logic_error &e) {
            std::cout << e.what() << std::endl;
            continue;
        } catch (const std::bad_alloc &e) {
            std::cout << "problem memory allocation: " << e.what() << std::endl;
            return 2;
        } catch (const std::exception &e) {
            std::cout << "unknown error: " << e.what() << std::endl;
        }
    } while (op != 0);
    return 0;
}
