#include "../include/Employee.hpp"

Employee::Employee(int id, std::string name)
    : m_id(id), m_name(std::move(name))
{}

int Employee::id() const { return m_id; }
const std::string& Employee::name() const { return m_name; }
