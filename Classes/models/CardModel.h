#pragma once

#include "configs/models/CardResConfig.h"
#include "cocos2d.h"

// 单张卡牌运行时状态
class CardModel
{
public:
    int id;
    CardFaceType face;
    CardSuitType suit;
    bool isFaceUp;
    cocos2d::Vec2 position;

    CardModel()
        : id(-1)
        , face(CFT_NONE)
        , suit(CST_NONE)
        , isFaceUp(false)
        , position(cocos2d::Vec2::ZERO)
    {}
};
