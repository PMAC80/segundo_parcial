#include "../include/RawMaterial.hpp"

RawMaterial::RawMaterial(int id, std::string name, double price)
    : m_id(id), m_name(std::move(name)), m_price(price)
{}

int RawMaterial::id() const { return m_id; }
const std::string& RawMaterial::name() const { return m_name; }
double RawMaterial::price() const { return m_price; }
