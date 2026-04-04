#pragma once

#include "CardModel.h"
#include <vector>

// 全局运行状态
class GameModel
{
public:
    std::vector<CardModel> playfieldCards;
    std::vector<CardModel> stackCards;
    CardModel trayTopCard;

    GameModel() {}
};
