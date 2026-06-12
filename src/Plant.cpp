#include "Plant.h"

Plant::Plant(int row, int col, int hp, int cost, const std::string& name)
    : Entity(row, static_cast<float>(col), hp)
    , m_cost(cost)
    , m_name(name)
{}
