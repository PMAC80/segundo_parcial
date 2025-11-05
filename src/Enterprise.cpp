#include "../include/Enterprise.hpp"

Enterprise::Enterprise(std::string name)
    : m_name(std::move(name))
{}

const std::string& Enterprise::name() const {
    return m_name;
}
