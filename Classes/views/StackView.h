#pragma once

#include "cocos2d.h"
#include "CardView.h"
#include "models/CardModel.h"
#include <functional>

class StackView : public cocos2d::Node
{
public:
    static StackView* create();

    void initWithTrayCard(const CardModel& trayCard);
    void updateTrayTopCard(const CardModel& card);
    void playStackToTray(const CardModel& newTrayCard, const std::function<void()>& onComplete);
    cocos2d::Vec2 getTrayTopCardPosition() const;
    void setOnStackClickCallback(const std::function<void()>& callback);
    void setStackInteractable(bool interactable);
    void updateStackCount(int count);

private:
    bool init();
    void _setupStackPile();
    void _setupTrayArea();

    cocos2d::Sprite* _stackPile;
    cocos2d::Label* _stackCountLabel;
    CardView* _trayTopCardView;
    bool _stackInteractable;
    std::function<void()> _onStackClickCallback;

    static const float kStackPileX;
    static const float kTrayCardX;
    static const float kAreaCenterY;
};
