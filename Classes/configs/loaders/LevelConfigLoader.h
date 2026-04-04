#pragma once

#include "configs/models/LevelConfig.h"
#include <string>

class LevelConfigLoader {
public:
    static LevelConfig loadLevelConfig(int levelId);

private:
    static LevelConfig _parseFromJson(const std::string& jsonStr);
};
