#include "../include/Order.hpp"
#include <algorithm>

Order::Order(int id, const Provider& provider, const std::string& date, int creatorId)
    : m_id(id), m_provider(provider), m_date(date), m_creatorId(creatorId)
{}

int Order::id() const { return m_id; }
const std::string& Order::date() const { return m_date; }
const Provider& Order::provider() const { return m_provider; }

void Order::addRawMaterial(const RawMaterial& m) {
    m_rawMaterials.push_back(m);
}

const std::vector<RawMaterial>& Order::rawMaterials() const { return m_rawMaterials; }

int Order::creatorId() const { return m_creatorId; }
