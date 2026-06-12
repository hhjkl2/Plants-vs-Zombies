#pragma once

#include "Config.h"

class SunManager {
public:
    SunManager();

    void update(float dt);

    int  getSunCount() const { return m_sunCount; }
    void addSun(int amount);
    bool trySpend(int amount);   // returns false if insufficient sun

private:
    int   m_sunCount = Config::INITIAL_SUN;
    float m_skyTimer = Config::SKY_SUN_INTERVAL;
};
