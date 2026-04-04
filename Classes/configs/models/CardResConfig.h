#pragma once

#include <string>

// 花色类型
enum CardSuitType {
    CST_NONE     = -1,
    CST_CLUBS    = 0,   // 梅花
    CST_DIAMONDS = 1,   // 方块
    CST_HEARTS   = 2,   // 红桃
    CST_SPADES   = 3,   // 黑桃
    CST_NUM_CARD_SUIT_TYPES
};

// 正面类型
enum CardFaceType {
    CFT_NONE  = -1,
    CFT_ACE   = 0,
    CFT_TWO   = 1,
    CFT_THREE = 2,
    CFT_FOUR  = 3,
    CFT_FIVE  = 4,
    CFT_SIX   = 5,
    CFT_SEVEN = 6,
    CFT_EIGHT = 7,
    CFT_NINE  = 8,
    CFT_TEN   = 9,
    CFT_JACK  = 10,
    CFT_QUEEN = 11,
    CFT_KING  = 12,
    CFT_NUM_CARD_FACE_TYPES
};

// 工具类
class CardResConfig {
public:
    static std::string getBigNumberImagePath(CardFaceType face, CardSuitType suit);
    static std::string getSmallNumberImagePath(CardFaceType face, CardSuitType suit);
    static std::string getSuitImagePath(CardSuitType suit);
    static std::string getCardBackImagePath();

private:
    static std::string _getColorString(CardSuitType suit);
    static std::string _getFaceString(CardFaceType face);
};
