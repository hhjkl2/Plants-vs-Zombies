#pragma once

#include "Zombie.h"

// ================================================================
//  NormalZombie
// ================================================================
class NormalZombie : public Zombie {
public:
    NormalZombie(int row, float startCol);
};

// ================================================================
//  ConeZombie — has a traffic cone for armor
// ================================================================
class ConeZombie : public Zombie {
public:
    ConeZombie(int row, float startCol);
};

// ================================================================
//  BucketZombie — has a metal bucket for heavy armor
// ================================================================
class BucketZombie : public Zombie {
public:
    BucketZombie(int row, float startCol);
};
