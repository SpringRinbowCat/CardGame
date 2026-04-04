#include "CardResConfig.h"

std::string CardResConfig::getBigNumberImagePath(CardFaceType face, CardSuitType suit)
{
    return "res/number/big_" + _getColorString(suit) + "_" + _getFaceString(face) + ".png";
}

std::string CardResConfig::getSmallNumberImagePath(CardFaceType face, CardSuitType suit)
{
    return "res/number/small_" + _getColorString(suit) + "_" + _getFaceString(face) + ".png";
}

std::string CardResConfig::getSuitImagePath(CardSuitType suit)
{
    switch (suit)
    {
        case CST_CLUBS:    return "res/suits/club.png";
        case CST_DIAMONDS: return "res/suits/diamond.png";
        case CST_HEARTS:   return "res/suits/heart.png";
        case CST_SPADES:   return "res/suits/spade.png";
        default:           return "";
    }
}

std::string CardResConfig::getCardBackImagePath()
{
    return "res/card_general.png";
}

std::string CardResConfig::_getColorString(CardSuitType suit)
{
    if (suit == CST_DIAMONDS || suit == CST_HEARTS)
        return "red";
    return "black";
}

std::string CardResConfig::_getFaceString(CardFaceType face)
{
    switch (face)
    {
        case CFT_ACE:   return "A";
        case CFT_TWO:   return "2";
        case CFT_THREE: return "3";
        case CFT_FOUR:  return "4";
        case CFT_FIVE:  return "5";
        case CFT_SIX:   return "6";
        case CFT_SEVEN: return "7";
        case CFT_EIGHT: return "8";
        case CFT_NINE:  return "9";
        case CFT_TEN:   return "10";
        case CFT_JACK:  return "J";
        case CFT_QUEEN: return "Q";
        case CFT_KING:  return "K";
        default:        return "";
    }
}
