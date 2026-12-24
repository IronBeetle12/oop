#include "tableRes.hpp"
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace Table {
    std::vector<Res::Resource>::iterator ResTable::findPos(const std::string &name) noexcept {
        auto it = std::lower_bound(table.begin(), table.end(), name, 
            [](const Res::Resource &res, const std::string &nameToFind) {
            return res.getName() < nameToFind;
        });
        return it; 
    }
    std::vector<Res::Resource>::const_iterator ResTable::findPos(const std::string &name) const noexcept {
        auto it = std::lower_bound(table.begin(), table.end(), name, 
            [](const Res::Resource &res, const std::string &nameToFind) {
            return res.getName() < nameToFind;
        });
        return it; 
    }
    
    ResTable::ResTable(const std::vector<Res::Resource> &newResources, uint newCap): cap(newCap) {
        if (newResources.size() > cap) {
            throw std::length_error("dont enough cap");
        }
        auto tmp = newResources;
        std::sort(tmp.begin(), tmp.end(), [](const Res::Resource &res1, const Res::Resource &res2) {
                return res1.getName() < res2.getName();
                });
        table.reserve(cap);
        for (const auto &curRes : tmp) {
            if (!table.empty() && table.back().getName() == curRes.getName()) {
                table.back() = table.back() + curRes;
            } else {
                table.push_back(curRes);
            }
        }
    } 
    
    ResTable::ResTable(std::vector<Res::Resource> &&newResources, uint newCap): cap(newCap) {
        if (newResources.size() > cap) {
            throw std::length_error("dont enough cap");
        }
        std::sort(newResources.begin(), newResources.end(), [](const Res::Resource &res1, const Res::Resource &res2) {
                return res1.getName() < res2.getName();
                });
        table.reserve(cap);
        for (auto &curRes : newResources) {
            if (!table.empty() && table.back().getName() == curRes.getName()) {
                table.back() = table.back() + curRes;
            } else {
                table.push_back(std::move(curRes));
            }
        }
    } 

    ResTable& ResTable::operator += (const Res::Resource &o) {
        auto it = this->findPos(o.getName());
        if (it != table.end() && it->getName() == o.getName()) {
            *it = *it + o;
            return *this;
        }
        if (table.size() == cap) {
            throw std::length_error("not enough capacity");
        }
        table.insert(it, o);
        return *this;
    }
    
    Res::Resource& ResTable::operator [] (const std::string &name) {
        auto it= this->findPos(name);
        if (it == table.end() || it->getName() != name) {
            throw std::out_of_range("element with this name not found");
        }
        return *it;
    }
    const Res::Resource& ResTable::operator [] (const std::string &name) const {
        auto it= this->findPos(name);
        if (it == table.end() || it->getName() != name) {
            throw std::out_of_range("element with this name not found");
        }
        return *it;
    } 
    ResTable ResTable::operator * (uint amount) const {
        ResTable newTable(*this);
        for (auto &cur : newTable.table) {
            cur *= amount;
        }
        return newTable;
    }

    ResTable::TableStatus ResTable::status() const noexcept {
        if (table.empty()) {
            return TableStatus::Empty;
        } else if (table.size() == cap) {
            return TableStatus::Full;
        }
        return TableStatus::Part;
    }
    
    void ResTable::delRes(const std::string &name) {
        auto it = this->findPos(name);
        if (it == table.end() || it->getName() != name) {
            throw std::out_of_range("element with this name not found");
        }
        table.erase(it);
    }
    
    double ResTable::getTotalProfit() const noexcept {
        double totalProfit{};
        for (const auto &i : table) {
            totalProfit += i.getWeekProfit(); 
        }
        return totalProfit;
    }
    
    void ResTable::resRename(const std::string &oldName, const std::string &newName) {
        if (oldName == newName) {
            throw std::invalid_argument("same names");
        }
        if (newName.empty()) {
            throw std::invalid_argument("empty string");
        }
        auto oldIt = this->findPos(oldName);
        if (oldIt == table.end() || oldIt->getName() != oldName) {
            throw std::out_of_range("element with this name not found");
        }
        auto newIt = this->findPos(newName);
        if (newIt != table.end() && newIt->getName() == newName) {
            throw std::invalid_argument("new name already exists");
        }
        std::size_t oldIndex = std::distance(table.begin(), oldIt);
        std::size_t newIndex = std::distance(table.begin(), newIt);
        Res::Resource newRes = *oldIt;
        newRes.setName(newName);
        table.erase(table.begin() + oldIndex);
        newIndex = (newIndex > oldIndex) ? newIndex - 1 : newIndex;
        table.insert(table.begin() + newIndex, std::move(newRes));
    }
   
    std::ostream& ResTable::output(std::ostream &out) const {
        if (table.empty()) {
            out << "table is empty\n";
            return out;
        }
        for (const auto &cur : table) {
            out << cur;
        }
        return out;
    }
    
    std::istream& ResTable::input(std::istream &in) {
        uint cap{}, size{};
        in >> cap >> size;
        if (in.fail()) {
            return in;
        }
        if (size > cap) {
            in.setstate(std::ios::failbit);
            return in;
        }
        std::vector<Res::Resource> resources;
        try {
            resources.reserve(cap);
            for (size_t i = 0; i < size; i++) {
                Res::Resource newRes;
                in >> newRes;
                if (in.fail()) {
                    return in;
                }
                resources.push_back(newRes);
            }
            *this = ResTable(std::move(resources), cap);
        } catch (...) {
            in.setstate(std::ios::failbit);
            return in;
        }
        return in;
    }   

    std::ostream& operator << (std::ostream &out, const ResTable &resTable) {
        return resTable.output(out);
    }
    std::istream& operator >> (std::istream &in, ResTable &resTable) {
        return resTable.input(in); 
    }
}
