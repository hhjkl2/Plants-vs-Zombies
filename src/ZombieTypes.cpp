#include "ZombieTypes.h"

NormalZombie::NormalZombie(int row, float startCol)
    : Zombie(row, startCol, Config::HP_NORMAL, Config::SPEED_NORMAL,
             Config::ZOMBIE_DPS, ZombieType::Normal)
{}

ConeZombie::ConeZombie(int row, float startCol)
    : Zombie(row, startCol, Config::HP_CONE, Config::SPEED_CONE,
             Config::ZOMBIE_DPS, ZombieType::Cone)
{}

BucketZombie::BucketZombie(int row, float startCol)
    : Zombie(row, startCol, Config::HP_BUCKET, Config::SPEED_BUCKET,
             Config::ZOMBIE_DPS, ZombieType::Bucket)
{}
