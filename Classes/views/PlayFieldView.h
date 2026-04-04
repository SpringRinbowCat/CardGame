#pragma once

#include "cocos2d.h"
#include "CardView.h"
#include "models/CardModel.h"
#include <functional>
#include <map>
#include <vector>

class PlayFieldView : public cocos2d::Node
{
public:
    static PlayFieldView* create();

    // 初始化所有桌面牌
    void initWithCards(const std::vector<CardModel>& cards);

    // 播放指定牌移动到底牌堆的动画
    void playCardMoveToTray(int cardId, const cocos2d::Vec2& trayPos, const std::function<void()>& onComplete);

    // 翻开指定牌
    void flipCard(int cardId);

    // 移除指定牌的视图
    void removeCard(int cardId);

    // 回退时把牌重新加回主牌区
    void addCardBack(const CardModel& model);

    // 注册牌点击回调
    void setOnCardClickCallback(const std::function<void(int)>& callback);

private:
    bool init();

    std::map<int, CardView*> _cardViews;
    std::function<void(int)> _onCardClickCallback;
};
