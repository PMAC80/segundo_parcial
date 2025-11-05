#pragma once

#include <vector>
#include <string>
#include "RawMaterial.hpp"
#include "Provider.hpp"
#include "Employee.hpp"

class Order {
public:
    Order(int id, const Provider& provider, const std::string& date, int creatorId = -1);
    int id() const;
    const std::string& date() const;
    const Provider& provider() const;
    void addRawMaterial(const RawMaterial& m);
    const std::vector<RawMaterial>& rawMaterials() const;
    int creatorId() const;

private:
    int m_id;
    Provider m_provider;
    std::string m_date;
    std::vector<RawMaterial> m_rawMaterials;
    int m_creatorId;
};
