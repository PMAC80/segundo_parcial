#pragma once

#include <vector>
#include <string>
#include "RawMaterial.hpp"
#include "Provider.hpp"
#include "Employee.hpp"
#include "Order.hpp"

class ControllerApp {
public:
    ControllerApp();
    void loadProviders();
    void addRawMaterial();
    void listRawMaterials() const;
    void addEmployee();
    void createOrders();
    //...
    void addProvider();
    void listProviders() const;
    void updateProvider();
    void removeProvider();
    void showOrders() const;
    //...
    int mainEntry();

    std::vector<RawMaterial> m_rawMaterials;
    std::vector<Employee> m_employees;
    std::vector<Provider> m_providers;
    std::vector<Order> m_orders;
    
    int findProviderIndexById(int id) const;
    int findRawMaterialIndexById(int id) const;
    int findEmployeeIndexById(int id) const;
};
