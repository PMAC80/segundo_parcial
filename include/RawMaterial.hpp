#pragma once

#include <string>

class RawMaterial {
public:
    RawMaterial(int id, std::string name, double price);
    int id() const;
    const std::string& name() const;
    double price() const;

private:
    int m_id;
    std::string m_name;
    double m_price;
};
