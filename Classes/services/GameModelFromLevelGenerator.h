#pragma once

#include "configs/models/LevelConfig.h"
#include "models/GameModel.h"

class GameModelFromLevelGenerator {
public:
    static GameModel generateGameModel(const LevelConfig& config);

private:
    static CardModel _makeCardModel(const CardConfig& config, int id, bool isFaceUp);
};
