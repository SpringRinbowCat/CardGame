#include "GameModelFromLevelGenerator.h"

GameModel GameModelFromLevelGenerator::generateGameModel(const LevelConfig& config)
{
    GameModel gameModel;
    int idCounter = 0;

    for (const auto& cardConfig : config.playfield)
    {
        CardModel card = _makeCardModel(cardConfig, idCounter++, true);
        gameModel.playfieldCards.push_back(card);
    }

    // 第一张牌翻开
    gameModel.trayTopCard = _makeCardModel(config.stack[0], idCounter++, true);
    for (int i = 1; i < (int)config.stack.size(); i++)
    {
        CardModel card = _makeCardModel(config.stack[i], idCounter++, false);
        gameModel.stackCards.push_back(card);
    }

    return gameModel;
}

CardModel GameModelFromLevelGenerator::_makeCardModel(const CardConfig& config, int id, bool isFaceUp)
{
    CardModel card;
    card.id = id;
    card.face = config.cardFace;
    card.suit = config.cardSuit;
    card.isFaceUp = isFaceUp;
    card.position = config.position;
    return card;
}
