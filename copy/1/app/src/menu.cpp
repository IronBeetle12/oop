#include "menu.hpp"
#include "tableRes.hpp"
#include "res.hpp"
#include <iostream>
#include <ostream>

bool tableEmpty(const Table::ResTable &table) {
    if (table.getTable().empty()) {
        std::cout << "table is empty\n";
        return true;
    }
    return false;
}

void opTableExit(Table::ResTable &table) {
    (void)table;
}

void opTableAddRes(Table::ResTable &table) {
    Res::Resource newRes;
    std::string name{};
    double demand{}, prod{}, price{};
    std::cout << "enter the resource:\n";
    while (!(getValue(name, "name")));
    newRes.setName(name);
    while (!(getValue(demand, "demand")));
    newRes.setDem(demand);
    while (!(getValue(prod, "production")));
    newRes.setProd(prod);
    while (!(getValue(price, "price")));
    newRes.setPrice(price);
    table += newRes;
}

void opTableDelRes(Table::ResTable &table) {
    if (tableEmpty(table)) {
        return;
    }
    std::string resName;
    while (!(getValue(resName, "name of resource")));
    table.delRes(resName);
}

void opTableOutput(Table::ResTable &table) {
    if (tableEmpty(table)) {
        return;
    }
    std::cout << table;
}

void opTableInput(Table::ResTable &table) {
    std::cout << "input format:\n1.capacity of table\n2.size of table(size <= capacity)\nResource: name, demand, production, price\n";
    while(!getValue(table, "table")); 
}

void opTableGetRes(Table::ResTable &table) {
    if (tableEmpty(table)) {
        return;
    }
    std::string resName{};
    Res::Resource res{};
    while (!(getValue(resName, "name of resource")));
    res = table[resName];
    std::cout << res << std::endl;
}

void opTableGetStatus(Table::ResTable &table) {
    using Status = Table::ResTable::TableStatus;
    Status st{Status::Empty};
    st = table.status();
    switch (st) {
        case Status::Empty:
            std::cout << "Status: empty\n";
            break;
        case Status::Part:
            std::cout << "Status: part fulled\n";
            break;
        case Status::Full:
            std::cout << "Status: full\n";
            break;
    } 
}

void opTableGetProfit(Table::ResTable &table) {
    if (tableEmpty(table)) {
        return;
    }
    double totalSum = table.getTotalProfit();
    std::cout << totalSum << std::endl;
}

void opTableResRename(Table::ResTable &table) {
    if (tableEmpty(table)) {
        return;
    }
    std::string newName{}, oldName{};
    while (!(getValue(oldName, "old name of resource")));
    while (!(getValue(newName, "new name of resource")));
    table.resRename(oldName, newName);
}

void opTableResIncrease(Table::ResTable &table) {
    if (tableEmpty(table)) {
        return;
    }
    uint amount;
    while (!(getValue(amount, "amount")));
    table = table * amount;
}

void printMenu() {
    std::cout << "\n$$$$$$ MENU $$$$$$\n" 
        << "0. Exit\n"
        << "1. Add resource to table\n"
        << "2. Delete resource from table\n"
        << "3. Print table\n"
        << "4. Input table\n"
        << "5. Get resource from table\n"
        << "6. Get status of table\n" 
        << "7. Get total profit\n" 
        << "8. Rename resource\n" 
        << "9. Increase resource\n\n"; 
}
