#pragma once

#include "cocos2d.h"
#include "PlayFieldView.h"
#include "StackView.h"
#include <functional>

// 游戏主场景
class GameView : public cocos2d::Scene
{
public:
    static GameView* create();

    PlayFieldView* getPlayFieldView() const;
    StackView* getStackView() const;

    // 注册回退按钮点击回调
    void setOnUndoClickCallback(const std::function<void()>& callback);

private:
    bool init();
    void _setupLayout();
    void _setupUndoButton();

    PlayFieldView* _playFieldView;
    StackView* _stackView;
    std::function<void()> _onUndoClickCallback;

    static const float kStackAreaHeight;
    static const float kDesignWidth;
    static const float kDesignHeight;
};
