#include "res.hpp"
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <string>

namespace Res {
    double Resource::validate(double value, const std::string& paramName) {
        if (!std::isfinite(value) || value < 0) {
            throw std::invalid_argument(paramName + " must be finite and not negative number");
        }
        return value;
    }
    
    const std::string& Resource::validate(const std::string &value, const std::string &paramName) {
        if (value.empty()) {
            throw std::invalid_argument(paramName + "cannot be empty");
        }
        return value;
    }

    
    Resource::Resource(const std::string &newName, double newDem, double newProd, double newPrice):
        name(validate(newName, "name")), 
        demand(validate(newDem, "demand")), 
        prod(validate(newProd, "production")), 
        price(validate(newPrice, "price")) {}
        
    Resource::Resource(std::string &&newName, double newDem, double newProd, double newPrice): 
        name(std::move(newName)), 
        demand(validate(newDem, "demand")), 
        prod(validate(newProd, "production")), 
        price(validate(newPrice, "price")) { validate(name, "name"); }

    Resource::Resource(const std::string &newName, double newPrice): 
        name(validate(newName, "name")), 
        price(validate(newPrice, "price")) {}
        
    Resource::Resource(std::string &&newName, double newPrice):
        name(std::move(newName)),
        price(validate(newPrice, "price")) { validate(name, "name"); }

    void Resource::setName(const std::string &newName) {
        name = validate(newName, "name");
    }
    void Resource::setName(std::string &&newName) {
        validate(newName, "name");
        name = std::move(newName);
    }
    void Resource::setDem(double newDem) {
        demand = validate(newDem, "demand"); 
    }
    void Resource::setProd(double newProd) {
        prod = validate(newProd, "production"); 
    }
    void Resource::setPrice(double newPrice) {
        price = validate(newPrice, "price"); 
    }

    Resource Resource::operator + (const Resource &o) const {
        if (name != o.getName()) {
            throw std::invalid_argument("its not same resources");
        }
        Resource newRes(name, demand + o.demand, prod + o.prod, std::min(price, o.price));
        return newRes;
    }
    std::strong_ordering Resource::operator <=> (const Resource &o) const noexcept {
        auto res = name <=> o.name;
        return res;
    }
    
    Resource& Resource::operator *= (uint amount) {
        if (amount == 0) {
            throw std::invalid_argument("amount cant be zero");
        }
        double newDem = validate(demand * static_cast<double>(amount), "demand");
        double newProd = validate(prod * static_cast<double>(amount), "production");
        demand = newDem;
        prod = newProd;
        return *this;
    }
    Resource Resource::operator * (uint amount) const {
        if (amount == 0) {
            throw std::invalid_argument("amount cant be zero");
        }
        Resource newRes(*this);
        newRes *= amount;
        return newRes;
    }
    double Resource::getWeekProfit() const noexcept {
        return 7.0 * price * (prod - demand);
    }

    std::ostream& Resource::output(std::ostream &out) const {
        out << "Resource: " << "name - " << name <<
            "; demand[kg/d] - " << demand <<
            "; production[kg/d] - " << prod <<
            "; price[s/u] - " << price << std::endl;
        return out;
    }
    
    std::istream& Resource::input(std::istream &in) {
        double demand{}, prod{}, price{};
        std::string name;
        Resource tmpRes{};
        try {
            in >> name >> demand >> prod >> price;
            if (in.fail()) {
                return in;
            }
            tmpRes.setName(name);
            tmpRes.setDem(demand);
            tmpRes.setProd(prod);
            tmpRes.setPrice(price);
            *this = std::move(tmpRes);
        } catch (...) {
            in.setstate(std::ios::failbit);
            return in;
        }
        return in;
    }

    std::ostream& operator << (std::ostream &out, const Resource &res) {
        return res.output(out);
    }
    
    std::istream& operator >> (std::istream &in, Resource &res) {
        return res.input(in); 
    }
}
