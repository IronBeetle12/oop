#include <algorithm>
#include <catch2/catch_all.hpp>
#include <catch2/catch_test_macros.hpp>
#include <sstream>
#include <stdexcept>
#include <vector>
#include "tableRes.hpp"

using namespace Table;

TEST_CASE("Resource table class testing") {
    SECTION("Table constructors") {
        SECTION("default") {
            ResTable table;
            REQUIRE(table.getTable().empty());
            REQUIRE(table.getCap() == 4);
        }
        SECTION("full with correct data") {
            std::vector<Res::Resource> res;
            res.push_back({"r1", 12, 13, 14});
            res.push_back({"r2", 22, 23, 24});
            res.push_back({"r3", 32, 33, 34});
            res.push_back({"r4", 42, 43, 44});
            res.push_back({"r5", 52, 53, 54});
            ResTable table = ResTable(res, 6);
            REQUIRE(table.getTable().size() == 5);
            REQUIRE(table.getTable().at(1).getName() == "r2");
            REQUIRE(table.getCap() == 6);
        }
        SECTION("full with sames resources") {
            std::vector<Res::Resource> res;
            res.push_back({"r1", 12, 13, 14});
            res.push_back({"r2", 22, 23, 24});
            res.push_back({"r3", 32, 33, 34});
            res.push_back({"r3", 42, 43, 44});
            ResTable table = ResTable(res, 6);
            REQUIRE(table.getTable().size() == 3);
            REQUIRE(table.getTable().at(2).getName() == "r3");
            REQUIRE(table.getCap() == 6);
            ResTable tableNew = ResTable(std::move(res), 5);
            REQUIRE(tableNew.getTable().size() == 3);
            REQUIRE(tableNew.getTable().at(2).getName() == "r3");
            REQUIRE(tableNew.getCap() == 5);
        }
        SECTION("size more than cap") {
            std::vector<Res::Resource> res;
            res.push_back({"r1", 12, 13, 14});
            res.push_back({"r2", 22, 23, 24});
            res.push_back({"r3", 32, 33, 34});
            res.push_back({"r4", 42, 43, 44});
            res.push_back({"r5", 52, 53, 54});
            ResTable table, tableNew;
            REQUIRE_THROWS_AS(table = ResTable(res, 3), std::length_error);
            REQUIRE_THROWS_AS(tableNew = ResTable(std::move(res), 2), std::length_error);
        }
        SECTION("check sort data") {
            std::vector<Res::Resource> res;
            res.push_back({"r5", 12, 13, 14});
            res.push_back({"r3", 22, 23, 24});
            res.push_back({"r4", 32, 33, 34});
            res.push_back({"r2", 42, 43, 44});
            res.push_back({"r1", 52, 53, 54});
            ResTable table = ResTable(res, 5);
            REQUIRE(std::is_sorted(table.getTable().begin(), table.getTable().end()));
            REQUIRE(table.getTable()[0].getName() == "r1");
            REQUIRE(table.getTable()[1].getName() == "r2");
            REQUIRE(table.getTable()[2].getName() == "r3");
            REQUIRE(table.getTable()[3].getName() == "r4");
            REQUIRE(table.getTable()[4].getName() == "r5");
        }
    }

    SECTION("Getters") {
        SECTION("Table") {
            std::vector<Res::Resource> res;
            res.push_back({"r5", 12, 13, 14});
            res.push_back({"r3", 22, 23, 24});
            res.push_back({"r4", 32, 33, 34});
            res.push_back({"r2", 42, 43, 44});
            res.push_back({"r1", 52, 53, 54});
            ResTable table = ResTable(res, 5);
            REQUIRE(table.getTable().size() == 5);
        }
        SECTION("Cap") {
            ResTable table;
            REQUIRE(table.getCap() == 4);
        }
    }

    SECTION("operator +=") {
        SECTION("insert keeps sorted order") {
            ResTable table;
            table += Res::Resource{"r3", 12, 13, 14};
            table += Res::Resource{"r1", 12, 13, 14};
            table += Res::Resource{"r2", 12, 13, 14};
            REQUIRE(std::is_sorted(table.getTable().begin(), table.getTable().end()));
        }
        SECTION("insert at begin") {
            ResTable table;
            table += Res::Resource{"r3", 12, 13, 14};
            table += Res::Resource{"r1", 12, 13, 14};
            REQUIRE(table.getTable()[0].getName() == "r1");
        }
        SECTION("existing resource merges") {
            ResTable table;
            table += Res::Resource{"r", 11, 12, 54};
            table += Res::Resource{"r", 21, 33, 42};
            REQUIRE(table.getTable().size() == 1);
            REQUIRE(table.getTable()[0].getDem() == 32);
            REQUIRE(table.getTable()[0].getProd() == 45);
            REQUIRE(table.getTable()[0].getPrice() == 42);
        }
        SECTION("full table") {
            ResTable table;
            table += Res::Resource{"r1", 1, 1, 1};
            table += Res::Resource{"r2", 1, 1, 1};
            table += Res::Resource{"r3", 1, 1, 1};
            table += Res::Resource{"r4", 1, 1, 1};
            Res::Resource r5{"r5", 1, 1, 1};
            REQUIRE(table.status() == Table::ResTable::TableStatus::Full);
            REQUIRE_THROWS_AS(table += r5, std::length_error);
        }
        SECTION("full table and we add same resource") {
            ResTable table;
            table += Res::Resource{"r1", 1, 1, 1};
            table += Res::Resource{"r2", 1, 1, 1};
            table += Res::Resource{"r3", 1, 1, 1};
            table += Res::Resource{"r4", 1, 1, 1};
            REQUIRE_NOTHROW(table += Res::Resource{"r1", 5, 5, 10});
            REQUIRE(table["r1"].getDem() == 6);
            REQUIRE(table["r1"].getProd() == 6);
            REQUIRE(table["r1"].getPrice() == 1);
        }
    }
    
    SECTION("operator[]") {
        SECTION("usual") {
ResTable table;
            table += Res::Resource{"res", 1, 2, 3};
            REQUIRE(table["res"].getDem() == 1);
            REQUIRE(table["res"].getProd() == 2);
            REQUIRE(table["res"].getPrice() == 3);
            table["res"].setDem(123);
            REQUIRE(table["res"].getDem() == 123);
        }
        SECTION("not exist resource") {
            ResTable table;
            table += Res::Resource{"res", 1, 2, 3};
            REQUIRE_THROWS_AS(table["resUnknown"], std::out_of_range);
        }
        SECTION("const") {
            ResTable table;
            table += Res::Resource{"res", 1, 2, 3};
            const ResTable &ctable = table;
            REQUIRE(ctable["res"].getDem() == 1);
            REQUIRE(ctable["res"].getProd() == 2);
            REQUIRE(ctable["res"].getPrice() == 3);
        }
        SECTION("const not exist resource") {
            ResTable table;
            table += Res::Resource{"res", 1, 2, 3};
            const ResTable &ctable = table;
            REQUIRE_THROWS_AS(ctable["resUnknown"], std::out_of_range);
        }
    }

    SECTION("operator *") {
        ResTable table;
        table += Res::Resource{"r1", 1, 2, 3};
        table += Res::Resource{"r2", 1, 4, 5};
        ResTable newTabel = table * 4;
        REQUIRE(newTabel["r1"].getDem() == 4);
        REQUIRE(newTabel["r1"].getProd() == 8);
        REQUIRE(newTabel["r1"].getPrice() == 3);
        REQUIRE(newTabel["r2"].getDem() == 4);
        REQUIRE(newTabel["r2"].getProd() == 16);
        REQUIRE(newTabel["r2"].getPrice() == 5);
        REQUIRE(table["r1"].getDem() == 1);
    }

    SECTION("status") {
        SECTION("empty") {
            ResTable table;
            REQUIRE(table.status() == Table::ResTable::TableStatus::Empty);
        }
        SECTION("part") {
            ResTable table;
            table += Res::Resource{"r", 1, 2, 3};
            REQUIRE(table.status() == Table::ResTable::TableStatus::Part);
        }
        SECTION("full") {
            std::vector<Res::Resource> res{Res::Resource{"r", 1 , 2, 3}};
            ResTable table{res, 1};
            REQUIRE(table.status() == Table::ResTable::TableStatus::Full);
        }
    }
    
    SECTION("delete resource") {
        SECTION("removes existing") {
            ResTable table;
            table += Res::Resource{"r1", 1, 2, 3};
            table += Res::Resource{"r2", 1, 2, 3};
            table.delRes("r1");
            REQUIRE(table.getTable().size() == 1);
            REQUIRE(table.getTable()[0].getName() == "r2");
        }
        SECTION("not exist") {
            ResTable table;
            REQUIRE_THROWS_AS(table.delRes("res"), std::out_of_range);
        }
    }

    SECTION("get total profit") {
        SECTION("positive") {
            ResTable table;
            table += Res::Resource{"Gold", 10, 12, 3};
            REQUIRE(table.getTotalProfit() == 42);
        }
        SECTION("negative") {
            ResTable table;
            table += Res::Resource{"Gold", 13, 7, 4}; 
            REQUIRE(table.getTotalProfit() == -168);
        }
        SECTION("zero") {
            ResTable table;
            table += Res::Resource{"Gold", 5, 5, 2};
            REQUIRE(table.getTotalProfit() == 0);
        }
    }

    SECTION("resource rename") {
        SECTION("check sort status after rename") {
            SECTION("right") {
                ResTable table;
                table += Res::Resource{"resB2", 12,13,14};
                table += Res::Resource{"resC3", 12,13,14};
                table += Res::Resource{"resD4", 12,13,14};
                table.resRename("resC3", "resA1");
                REQUIRE(table.getTable()[0].getName() == "resA1");
                REQUIRE(table.getTable()[1].getName() == "resB2");
                REQUIRE(table.getTable()[2].getName() == "resD4");
            }
            SECTION("middle") {
                ResTable table;
                table += Res::Resource{"resA1", 12,13,14};
                table += Res::Resource{"resB2", 12,13,14};
                table += Res::Resource{"resD4", 12,13,14};
                table.resRename("resB2", "resC3");
                REQUIRE(table.getTable()[0].getName() == "resA1");
                REQUIRE(table.getTable()[1].getName() == "resC3");
                REQUIRE(table.getTable()[2].getName() == "resD4");
            }
            SECTION("middle") {
                ResTable table;
                table += Res::Resource{"resA1", 12,13,14};
                table += Res::Resource{"resB2", 12,13,14};
                table += Res::Resource{"resC3", 12,13,14};
                table.resRename("resA1", "resD4");
                REQUIRE(table.getTable()[0].getName() == "resB2");
                REQUIRE(table.getTable()[1].getName() == "resC3");
                REQUIRE(table.getTable()[2].getName() == "resD4");
            }
        }
        SECTION("same names") {
            ResTable table;
            table += Res::Resource{"res", 12,13,14};
            REQUIRE_THROWS_AS(table.resRename("res", "res"), std::invalid_argument);
        }
        SECTION("element not exist") {
            ResTable table;
            table += Res::Resource{"res", 12,13,14};
            REQUIRE_THROWS_AS(table.resRename("resNotExist", "new"), std::out_of_range);
        }
        SECTION("element with new name already exists") {
            ResTable table;
            table += Res::Resource{"res1", 12,13,14};
            table += Res::Resource{"res2", 12,13,14};
            REQUIRE_THROWS_AS(table.resRename("res1", "res2"), std::invalid_argument);
        }
        SECTION("empty new name") {
            ResTable table;
            table += Res::Resource{"res", 1, 2, 3};
            REQUIRE_THROWS_AS(table.resRename("res", ""), std::invalid_argument);
        }
    }
   
    SECTION("operator<<") {
        SECTION("empty") {
            ResTable table;
            std::ostringstream out;
            out << table;
            REQUIRE(out.str() == "table is empty\n");
        }
        SECTION("not empty") {
            ResTable table;
            table += Res::Resource{"r1", 11, 11, 11};
            table += Res::Resource{"r2", 22, 32, 42};
            std::ostringstream out;
            out << table;
            auto s = out.str();
            REQUIRE(s == "Resource: name - r1; demand[kg/d] - 11; production[kg/d] - 11; price[s/u] - 11\nResource: name - r2; demand[kg/d] - 22; production[kg/d] - 32; price[s/u] - 42\n");
        }
    }

    SECTION("operator >>") {
        SECTION("valid") {
            ResTable table;
            std::istringstream in("3 2 res2 3 2 1 res1 1 2 3");
            in >> table;
            std::vector<Res::Resource> res = table.getTable();
            REQUIRE(table.getCap() == 3);
            REQUIRE(res[0].getName() == "res1");
            REQUIRE(res[0].getDem() == 1);
            REQUIRE(res[1].getName() == "res2");
            REQUIRE(res[1].getDem() == 3);
        }
        SECTION("invalid value for cap and size") {
            SECTION("cap") {
                ResTable table;
                std::istringstream in("c 2 res2 3 2 1");
                in >> table;
                REQUIRE(in.fail());
                REQUIRE(table.getTable().size() == 0);
                REQUIRE(table.getCap() == 4);
            }
            SECTION("size") {
                ResTable table;
                std::istringstream in("1 s res2 3 2 1");
                in >> table;
                REQUIRE(in.fail());
                REQUIRE(table.getTable().size() == 0);
                REQUIRE(table.getCap() == 4);
            }
        }
        SECTION("size > cap") {
            ResTable table;
            table += Res::Resource{"oneRes", 3};
            std::istringstream in("1 2 res2 3 2 1");
            in >> table;
            REQUIRE(in.fail());
            REQUIRE(table.getTable()[0].getName() == "oneRes");
            REQUIRE(table.getTable()[0].getPrice() == 3);
            REQUIRE(table.getCap() == 4);
        }
        SECTION("invalid value for resource") {
            SECTION("first input resource") {
                ResTable table;
                table += Res::Resource{"oneRes", 3};
                std::istringstream in("3 1 res2 str 2 1");
                in >> table;
                REQUIRE(in.fail());
                REQUIRE(table.getTable()[0].getName() == "oneRes");
                REQUIRE(table.getTable()[0].getPrice() == 3);
                REQUIRE(table.getCap() == 4);
            }
            SECTION("middle input resource") {
                ResTable table;
                table += Res::Resource{"oneRes", 3};
                std::istringstream in("3 2 res2 3 2 1 res1 1 str 3");
                in >> table;
                REQUIRE(in.fail());
                REQUIRE(table.getTable()[0].getName() == "oneRes");
                REQUIRE(table.getTable()[0].getPrice() == 3);
                REQUIRE(table.getCap() == 4);
            }
        }
    }
}
