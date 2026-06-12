#pragma once

enum class PlantType {
    None = -1,
    Peashooter = 0,
    Sunflower = 1,
    WallNut = 2,
    CherryBomb = 3,
    Count = 4
};

enum class ZombieType {
    Normal = 0,
    Cone = 1,
    Bucket = 2
};

enum class EntityType {
    Peashooter,
    Sunflower,
    WallNut,
    CherryBomb,
    NormalZombie,
    ConeZombie,
    BucketZombie,
    Projectile
};
