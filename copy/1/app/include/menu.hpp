#ifndef MENU_H
#define MENU_H

#include "tableRes.hpp"
#include "errors.hpp"
#include <iostream>
#include <format>

using opFuncTable = void (*)(Table::ResTable&);
template <typename T>
bool getValue(T &val, const std::string &enterStr) {
    bool flag = true;
    std::cout << std::format("enter the {}: ", enterStr) << std::endl;
    std::cin >> val;
    if (std::cin.eof()) {
        throw exit_request();
    } else if (std::cin.bad()) {
        throw stream_error("problem with stream");
    } else if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "please enter new value:\n ";
        flag = false;
    }
    return flag;
}

void opTableExit(Table::ResTable&);
void opTableAddRes(Table::ResTable&);
void opTableDelRes(Table::ResTable&);
void opTableOutput(Table::ResTable&);
void opTableInput(Table::ResTable&);
void opTableGetRes(Table::ResTable&);
void opTableGetStatus(Table::ResTable&);
void opTableGetProfit(Table::ResTable&);
void opTableResRename(Table::ResTable&);
void opTableResIncrease(Table::ResTable&);

void printMenu();

#endif
