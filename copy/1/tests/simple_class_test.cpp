#include <catch2/catch_all.hpp>
#include <catch2/catch_test_macros.hpp>
#include <compare>
#include <sstream>
#include <stdexcept>
#include "res.hpp"

using namespace Res;

TEST_CASE("Resource class testing") {
    SECTION("Resource constructors") {
        SECTION("Default") {
            Resource r;
            REQUIRE(r.getDem() == 0);
            REQUIRE(r.getName() == "");
            REQUIRE(r.getPrice() == 0);
            REQUIRE(r.getProd() == 0);
        }
        SECTION("Full") {
            Resource r{"First", 12, 32, 14};
            REQUIRE(r.getName() == "First");
            REQUIRE(r.getDem() == 12);
            REQUIRE(r.getProd() == 32);
            REQUIRE(r.getPrice() == 14);
        }
        SECTION("Name and price") {
            Resource r{"First", 123};
            REQUIRE(r.getName() == "First");
            REQUIRE(r.getDem() == 0);
            REQUIRE(r.getProd() == 0);
            REQUIRE(r.getPrice() == 123);
            std::string name = "Second";
            Resource r1{name, 12};
            REQUIRE(r1.getName() == "Second");
            REQUIRE(r1.getDem() == 0);
            REQUIRE(r1.getProd() == 0);
            REQUIRE(r1.getPrice() == 12);
        }
        SECTION("empty name") {
            Resource r1;
            REQUIRE_THROWS_AS((r1 = Resource{"", 1, 2 , 3}), std::invalid_argument);
            REQUIRE(r1.getName() == "");
            REQUIRE(r1.getDem() == 0);
            REQUIRE(r1.getProd() == 0);
            REQUIRE(r1.getPrice() == 0);
        }
    }

    SECTION("Getters") {
        Resource r{"Bla", 12, 11, 10};
        SECTION("name") {
            REQUIRE(r.getName() == "Bla");
        }
        SECTION("demand") {
            REQUIRE(r.getDem() == 12);
        }
        SECTION("production") {
            REQUIRE(r.getProd() == 11);
        }
        SECTION("price") {
            REQUIRE(r.getPrice() == 10);
        }
    }

    SECTION("Setters") {
        Resource r{"Bla", 12, 11, 10};
        SECTION("name") {
            r.setName("New");
            REQUIRE(r.getName() == "New");
            REQUIRE_THROWS_AS(r.setName(""), std::invalid_argument);
        }
        SECTION("demand") {
            r.setDem(1);
            REQUIRE(r.getDem() == 1);
            REQUIRE_THROWS_AS(r.setDem(-150), std::invalid_argument);
        }
        SECTION("production") {
            r.setProd(2);
            REQUIRE(r.getProd() == 2);
            REQUIRE_THROWS_AS(r.setProd(-10), std::invalid_argument);
        }
        SECTION("price") {
            r.setPrice(3);
            REQUIRE(r.getPrice() == 3);
            REQUIRE_THROWS_AS(r.setPrice(-50), std::invalid_argument);
        }
    }
    
    SECTION("operator +") {
        SECTION("same resources(with same names)") {
            Resource r1{"f", 1, 2, 3};
            Resource r2{"f", 2, 3, 4};
            Resource res = r1 + r2;
            REQUIRE(res.getName() == "f");
            REQUIRE(res.getDem() == r1.getDem() + r2.getDem());
            REQUIRE(res.getProd() == r1.getProd() + r2.getProd());
            REQUIRE(res.getPrice() == 3);
        }
        SECTION("diffrent resources") {
            Resource r1{"f", 1, 2, 3};
            Resource r2{"s", 2, 3, 4};
            REQUIRE_THROWS_AS(r1 + r2, std::invalid_argument);
        }
        SECTION("check status resources after operation") {
            Resource r1{"f", 1, 2, 3};
            Resource r2{"f", 2, 3, 4};
            (void)(r1 + r2);
            REQUIRE(r1.getName() == "f");
            REQUIRE(r1.getDem() == 1);
            REQUIRE(r1.getProd() == 2);
            REQUIRE(r1.getPrice() == 3);
            REQUIRE(r2.getName() == "f");
            REQUIRE(r2.getDem() == 2);
            REQUIRE(r2.getProd() == 3);
            REQUIRE(r2.getPrice() == 4);
        }
    }

    SECTION("operator <=>") {
        Resource r1{"name1", 3};
        Resource r2{"name2", 2};
        Resource r3{"name1", 1};
        SECTION("less") {
            REQUIRE((r1 <=> r2) == std::strong_ordering::less);
        }
        SECTION("greater") {
            REQUIRE((r2 <=> r1) == std::strong_ordering::greater);
        }
        SECTION("equal") {
            REQUIRE((r1 <=> r3) == std::strong_ordering::equal);
        }
    }

    SECTION("operator *=") {
        SECTION("multiplies demand and production and not price") {
            Resource r1{"name", 12, 13, 134};
            r1 *= 2;
            REQUIRE(r1.getDem() == 24);
            REQUIRE(r1.getProd() == 26);
            REQUIRE(r1.getPrice() == 134);
        }
        SECTION("return value") {
            Resource r1{"name1", 12, 13, 123};
            Resource &res = (r1 *= 2);
            REQUIRE(&res == &r1);
        }
        SECTION("zero amount") {
            Resource r1{"name", 12, 13, 134};
            REQUIRE_THROWS_AS(r1 *= 0, std::invalid_argument);
            REQUIRE(r1.getName() == "name");
            REQUIRE(r1.getDem() == 12);
            REQUIRE(r1.getProd() == 13);
            REQUIRE(r1.getPrice() == 134);
        }
    }

    SECTION("operator *") {
        SECTION("check return value and source value") {
            Resource r1{"name", 123, 125, 100};
            Resource r2 = r1 * 3;
            REQUIRE(r1.getName() == "name");
            REQUIRE(r1.getDem() == 123);
            REQUIRE(r1.getProd() == 125);
            REQUIRE(r1.getPrice() == 100);
            REQUIRE(r2.getName() == "name");
            REQUIRE(r2.getDem() == 369);
            REQUIRE(r2.getProd() == 375);
            REQUIRE(r2.getPrice() == 100);
        }
        SECTION("zero amount") {
            Resource r1{"name", 123, 125, 100};
            REQUIRE_THROWS_AS(r1 * 0, std::invalid_argument);
            REQUIRE(r1.getName() == "name");
            REQUIRE(r1.getDem() == 123);
            REQUIRE(r1.getProd() == 125);
            REQUIRE(r1.getPrice() == 100);
        }
    }

    SECTION("week profit") {
        Resource r1{"name", 123, 125, 100};
        REQUIRE(r1.getWeekProfit() == 1400);
    }

    SECTION("operator <<") {
        Resource r{"water", 12, 23, 123};
        std::stringstream out;
        out << r;
        auto s = out.str();
        REQUIRE(s == "Resource: name - water; demand[kg/d] - 12; production[kg/d] - 23; price[s/u] - 123\n");
    }

    SECTION("operator >>") {
        SECTION("Correct") {
            Resource r("Cool", 123, 234, 345);
            std::stringstream in("First 12 13 14");
            in >> r;
            REQUIRE(r.getName() == "First");
            REQUIRE(r.getDem() == 12);
            REQUIRE(r.getProd() == 13);
            REQUIRE(r.getPrice() == 14);
            std::stringstream inNew("Second 21 22 23");
            inNew >> r;
            REQUIRE(r.getName() == "Second");
            REQUIRE(r.getDem() == 21);
            REQUIRE(r.getProd() == 22);
            REQUIRE(r.getPrice() == 23);
        }
        SECTION("incorrect values") {
            SECTION("negative demand") {
                Resource r("Cool", 123, 234, 345);
                std::stringstream in("First -12 34 214");
                in >> r;
                REQUIRE(in.fail());
                REQUIRE(r.getName() == "Cool");
            }
            SECTION("negative production") {
                Resource r("Cool", 123, 234, 345);
                std::stringstream in("First 321 -34 214");
                in >> r;
                REQUIRE(in.fail());
                REQUIRE(r.getName() == "Cool");
            }
            SECTION("negative price") {
                Resource r("Cool", 123, 234, 345);
                std::stringstream in("First 2 34 -214");
                in >> r;
                REQUIRE(in.fail());
                REQUIRE(r.getName() == "Cool");
                REQUIRE(r.getDem() == 123);
                REQUIRE(r.getProd() == 234);
                REQUIRE(r.getPrice() == 345);
            }
            SECTION("empty name") {
                Resource r("Cool", 123, 234, 345);
                std::stringstream in(" 2 34 -214");
                in >> r;
                REQUIRE(in.fail());
                REQUIRE(r.getName() == "Cool");
                REQUIRE(r.getDem() == 123);
                REQUIRE(r.getProd() == 234);
                REQUIRE(r.getPrice() == 345);
            }
        }
        SECTION("bad format") {
            Resource r{};
            std::stringstream in("First Second 12, 13");
            in >> r;
            REQUIRE(in.fail());
            REQUIRE(r.getName() == "");
            REQUIRE(r.getDem() == 0);
            REQUIRE(r.getProd() == 0);
            REQUIRE(r.getPrice() == 0);
        }
        SECTION("empty input") {
            Resource r{};
            std::stringstream in("");
            in >> r;
            REQUIRE(in.fail());
            REQUIRE(r.getName() == "");
            REQUIRE(r.getDem() == 0);
            REQUIRE(r.getProd() == 0);
            REQUIRE(r.getPrice() == 0);
        }
    }
}
