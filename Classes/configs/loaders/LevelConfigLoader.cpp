#include "LevelConfigLoader.h"
#include "cocos2d.h"
#include "json/rapidjson.h"
#include "json/document.h"

using namespace cocos2d;

LevelConfig LevelConfigLoader::loadLevelConfig(int levelId)
{
    std::string path = "res/levels/level_" + std::to_string(levelId) + ".json";
    std::string jsonStr = FileUtils::getInstance()->getStringFromFile(path);
    if (jsonStr.empty())
    {
        CCLOG("LevelConfigLoader: failed to load %s", path.c_str());
        return LevelConfig();
    }
    return _parseFromJson(jsonStr);
}

LevelConfig LevelConfigLoader::_parseFromJson(const std::string& jsonStr)
{
    LevelConfig config;

    rapidjson::Document doc;
    doc.Parse(jsonStr.c_str());

    if (doc.HasParseError() || !doc.IsObject())
    {
        CCLOG("LevelConfigLoader: JSON parse error");
        return config;
    }

    if (doc.HasMember("Playfield") && doc["Playfield"].IsArray())
    {
        for (auto& item : doc["Playfield"].GetArray())
        {
            CardConfig card;
            card.cardFace = static_cast<CardFaceType>(item["CardFace"].GetInt());
            card.cardSuit = static_cast<CardSuitType>(item["CardSuit"].GetInt());
            card.position = Vec2(
                item["Position"]["x"].GetFloat(),
                item["Position"]["y"].GetFloat()
            );
            config.playfield.push_back(card);
        }
    }

    if (doc.HasMember("Stack") && doc["Stack"].IsArray())
    {
        for (auto& item : doc["Stack"].GetArray())
        {
            CardConfig card;
            card.cardFace = static_cast<CardFaceType>(item["CardFace"].GetInt());
            card.cardSuit = static_cast<CardSuitType>(item["CardSuit"].GetInt());
            card.position = Vec2::ZERO;
            config.stack.push_back(card);
        }
    }

    return config;
}
