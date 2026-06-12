#include "SunManager.h"

SunManager::SunManager()
    : m_sunCount(Config::INITIAL_SUN)
    , m_skyTimer(Config::SKY_SUN_INTERVAL)
{}

void SunManager::update(float dt) {
    m_skyTimer -= dt;
    if (m_skyTimer <= 0.0f) {
        m_sunCount += Config::SKY_SUN_AMOUNT;
        m_skyTimer = Config::SKY_SUN_INTERVAL;
    }
}

void SunManager::addSun(int amount) {
    m_sunCount += amount;
}

bool SunManager::trySpend(int amount) {
    if (m_sunCount >= amount) {
        m_sunCount -= amount;
        return true;
    }
    return false;
}
