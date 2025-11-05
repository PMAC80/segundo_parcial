#pragma once

#include <string>

class Enterprise {
public:
    Enterprise(std::string name);
    virtual ~Enterprise() = default;

    const std::string& name() const;

private:
    std::string m_name;
};
