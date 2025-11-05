#pragma once

#include <string>

class Provider {
public:
    Provider(int id, std::string companyName);
    int id() const;
    const std::string& companyName() const;

private:
    int m_id;
    std::string m_companyName;
};
