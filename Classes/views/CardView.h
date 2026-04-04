#pragma once

#include "cocos2d.h"
#include "models/CardModel.h"
#include <functional>

// 单张牌UI
class CardView : public cocos2d::Node
{
public:
    static CardView* create(const CardModel& model);

    // 注册点击回调
    void setOnClickCallback(const std::function<void(int)>& callback);

    // 播放移动到目标位置的动画
    void moveTo(const cocos2d::Vec2& targetPos, float duration, const std::function<void()>& onComplete);

    // 设置是否可点击
    void setInteractable(bool interactable);

    // 翻开牌面
    void flipFaceUp();

    int getCardId() const;

private:
    bool init(const CardModel& model);

    void _setupSprites(const CardModel& model);
    void _setupTouchListener();

    cocos2d::Sprite* _cardFrame;
    cocos2d::Sprite* _cardBack;
    cocos2d::Sprite* _cardFront;
    cocos2d::Sprite* _cardSuit;   // 花色图标
    int _cardId;
    bool _interactable;
    std::function<void(int)> _onClickCallback;
};
