#pragma once

// these are parameters based on which a level will be crated 
/// @param float fillRatio - fraction of cells that hold a brick
/// @param int maxHP
/// @param float ballSpeed
struct LevelParameters {
    float fillRatio;
    int maxHP;
    float ballSpeed;

    // FACTORY (mam was, wzorce projektowe!) func to return LevelParameters with increaseed difficulty basaed on level
    static LevelParameters forLevel(int level);
};

