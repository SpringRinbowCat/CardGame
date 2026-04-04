#pragma once

#include "CardResConfig.h"
#include "cocos2d.h"
#include <vector>

struct CardConfig {
    CardFaceType cardFace;      // 点数
    CardSuitType cardSuit;      // 花色
    cocos2d::Vec2 position;     // 初位置
};

struct LevelConfig {
    std::vector<CardConfig> playfield;  // 主牌区
    std::vector<CardConfig> stack;      // 备用牌
};
