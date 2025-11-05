#include "../include/Provider.hpp"

Provider::Provider(int id, std::string companyName)
    : m_id(id), m_companyName(std::move(companyName))
{}

int Provider::id() const { return m_id; }
const std::string& Provider::companyName() const { return m_companyName; }
