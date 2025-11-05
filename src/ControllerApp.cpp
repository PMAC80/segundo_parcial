#include "../include/ControllerApp.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>

ControllerApp::ControllerApp() = default;

void ControllerApp::loadProviders() {
    if (!m_providers.empty()) return;
    m_providers.emplace_back(1, "Proveedor primera linea");
    m_providers.emplace_back(2, "Proveedor segunda linea");
}

void ControllerApp::addRawMaterial() {
    std::cout << "Ingrese id de la materia prima: ";
    int id = 0;
    if (!(std::cin >> id)) { std::cout << "Entrada inválida\n"; std::cin.clear(); std::cin.ignore(10000, '\n'); return; }
    std::cin.ignore(10000, '\n');
    std::cout << "Ingrese nombre de la materia prima: ";
    std::string name; std::getline(std::cin, name);
    std::cout << "Ingrese precio: ";
    double price = 0.0;
    if (!(std::cin >> price)) { std::cout << "Precio inválido\n"; std::cin.clear(); std::cin.ignore(10000, '\n'); return; }
    std::cin.ignore(10000, '\n');
    m_rawMaterials.emplace_back(id, name, price);
    std::cout << "Materia prima agregada con id=" << id << "\n";
}

void ControllerApp::listRawMaterials() const {
    if (m_rawMaterials.empty()) { std::cout << "(No hay materias primas)\n"; return; }
    for (const auto& m : m_rawMaterials) {
        std::cout << "  " << m.id() << " - " << m.name() << " @ " << m.price() << "\n";
    }
}

void ControllerApp::addEmployee() {
    std::cout << "Ingrese id del empleado: ";
    int id = 0;
    if (!(std::cin >> id)) { std::cout << "Entrada inválida\n"; std::cin.clear(); std::cin.ignore(10000, '\n'); return; }
    std::cin.ignore(10000, '\n');
    std::cout << "Ingrese nombre del empleado: ";
    std::string name;
    std::getline(std::cin, name);
    m_employees.emplace_back(id, name);
    std::cout << "Empleado agregado con id=" << id << "\n";
}

void ControllerApp::createOrders() {
    if (m_providers.empty() || m_rawMaterials.empty()) {
        std::cout << "Cargar proveedores y materias primas primero\n";
        return;
    }

    // read provider id robustly
    listProviders();
    int pidx = -1;
    while (pidx < 0) {
        std::cout << "Ingrese id del proveedor para el pedido: ";
        std::string line;
        if (!std::getline(std::cin, line) || line.empty()) {
            // if previous extraction left newline, try again to get a meaningful line
            if (!std::getline(std::cin, line)) { std::cout << "Entrada inválida\n"; return; }
        }
        try {
            int pid = std::stoi(line);
            pidx = findProviderIndexById(pid);
            if (pidx < 0) std::cout << "Proveedor no encontrado\n";
        } catch (...) {
            std::cout << "Entrada inválida, ingrese un número\n";
        }
    }

    // choose employee (optional)
    std::cout << "Empleados disponibles:\n";
    for (const auto& e : m_employees) {
        std::cout << "  " << e.id() << " - " << e.name() << "\n";
    }
    int creatorId = -1;
    while (true) {
        std::cout << "Ingrese id del empleado que crea el pedido (0 para ninguno): ";
        std::string line;
        if (!std::getline(std::cin, line) || line.empty()) {
            if (!std::getline(std::cin, line)) { break; }
        }
        try {
            int eid = std::stoi(line);
            if (eid == 0) { creatorId = -1; break; }
            if (findEmployeeIndexById(eid) >= 0) { creatorId = eid; break; }
            std::cout << "Empleado no encontrado\n";
        } catch (...) {
            std::cout << "Entrada inválida, ingrese un número\n";
        }
    }

    std::cout << "Ingrese fecha del pedido (YYYY-MM-DD): ";
    std::string date;
    if (!std::getline(std::cin, date) || date.empty()) {
        // try again if previous extraction left newline
        if (!std::getline(std::cin, date)) date = "2025-11-05";
    }
    if (date.empty()) date = "2025-11-05";

    Order o(static_cast<int>(m_orders.size()) + 1, m_providers[pidx], date, creatorId);

    while (true) {
        std::cout << "Materias primas disponibles:\n";
        for (const auto& m : m_rawMaterials) {
            std::cout << "  " << m.id() << " - " << m.name() << " @ " << m.price() << "\n";
        }
        std::cout << "Ingrese id de materia prima para añadir (0 para terminar): ";
        std::string line;
        if (!std::getline(std::cin, line) || line.empty()) {
            if (!std::getline(std::cin, line)) { std::cout << "Entrada inválida\n"; break; }
        }
        try {
            int mid = std::stoi(line);
            if (mid == 0) break;
            int midx = findRawMaterialIndexById(mid);
            if (midx < 0) { std::cout << "Materia prima no encontrada\n"; continue; }
            o.addRawMaterial(m_rawMaterials[midx]);
        } catch (...) {
            std::cout << "Entrada inválida, ingrese un número\n";
            continue;
        }
    }

    m_orders.push_back(o);
    std::cout << "Pedido creado con id=" << o.id() << "\n";
}

void ControllerApp::showOrders() const {
    if (m_orders.empty()) {
        std::cout << "(No hay pedidos)\n";
        return;
    }
    for (const auto& o : m_orders) {
        std::cout << "Order " << o.id() << " - provider: " << o.provider().companyName() << " date: " << o.date();
        if (o.creatorId() != -1) {
            // find employee name
            std::string ename = "(desconocido)";
            for (const auto& e : m_employees) if (e.id() == o.creatorId()) { ename = e.name(); break; }
            std::cout << " creator: " << ename;
        }
        std::cout << "\n";
        for (const auto& m : o.rawMaterials()) {
            std::cout << "  - " << m.name() << " @ " << m.price() << "\n";
        }
    }
}

// --- Provider CRUD and helpers ---

void ControllerApp::addProvider() {
    std::cout << "Ingrese nombre de la empresa del proveedor: ";
    std::cin >> std::ws;
    std::string name;
    std::getline(std::cin, name);
    int id = static_cast<int>(m_providers.size()) + 1;
    m_providers.emplace_back(id, name);
    std::cout << "Proveedor agregado con id=" << id << "\n";
}

void ControllerApp::listProviders() const {
    if (m_providers.empty()) { std::cout << "(No hay proveedores)\n"; return; }
    for (const auto& p : m_providers) {
        std::cout << "  " << p.id() << " - " << p.companyName() << "\n";
    }
}

void ControllerApp::updateProvider() {
    listProviders();
    std::cout << "Ingrese id del proveedor a actualizar: ";
    int id = 0;
    if (!(std::cin >> id)) { std::cout << "Entrada inválida\n"; return; }
    int idx = findProviderIndexById(id);
    if (idx < 0) { std::cout << "Proveedor no encontrado\n"; return; }
    std::cout << "Ingrese nuevo nombre de empresa: ";
    std::cin >> std::ws;
    std::string name; std::getline(std::cin, name);
    m_providers[idx] = Provider(id, name);
    std::cout << "Proveedor actualizado\n";
}

void ControllerApp::removeProvider() {
    listProviders();
    std::cout << "Ingrese id del proveedor a eliminar: ";
    int id = 0;
    if (!(std::cin >> id)) { std::cout << "Entrada inválida\n"; return; }
    int idx = findProviderIndexById(id);
    if (idx < 0) { std::cout << "Proveedor no encontrado\n"; return; }
    m_providers.erase(m_providers.begin() + idx);
    std::cout << "Proveedor eliminado\n";
}

int ControllerApp::findProviderIndexById(int id) const {
    for (size_t i = 0; i < m_providers.size(); ++i) if (m_providers[i].id() == id) return static_cast<int>(i);
    return -1;
}

int ControllerApp::findRawMaterialIndexById(int id) const {
    for (size_t i = 0; i < m_rawMaterials.size(); ++i) if (m_rawMaterials[i].id() == id) return static_cast<int>(i);
    return -1;
}

int ControllerApp::findEmployeeIndexById(int id) const {
    for (size_t i = 0; i < m_employees.size(); ++i) if (m_employees[i].id() == id) return static_cast<int>(i);
    return -1;
}

int ControllerApp::mainEntry() {
    // Providers are allowed to be hardcoded per assignment
    loadProviders();

    while (true) {
        std::cout << "\n--- Gestión de Compra de Materia Prima (C++) ---\n";
    std::cout << "1. Agregar Artículo\n";
    std::cout << "2. Listar Artículos\n";
    std::cout << "3. Cargar Proveedores (hardcoded)\n";
    std::cout << "4. Agregar Empleado\n";
    std::cout << "5. Crear Pedido\n";
    std::cout << "6. Mostrar Pedidos\n";
        std::cout << "0. Salir\n";
        std::cout << "Elija una opción: ";
        int choice = 0;
        if (!(std::cin >> choice)) break;
        std::cin.ignore(10000, '\n');
        switch (choice) {
            case 1: addRawMaterial(); break;
            case 2: listRawMaterials(); break;
            case 3: loadProviders(); std::cout << "Proveedores cargados\n"; break;
            case 4: addEmployee(); break;
            case 5: createOrders(); break;
            case 6: showOrders(); break;
            case 0: return 0;
            default: std::cout << "Opción inválida\n"; break;
        }
    }
    return 0;
}
