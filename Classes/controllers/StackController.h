#pragma once

#include "models/GameModel.h"
#include "views/StackView.h"
#include "managers/UndoManager.h"
#include <functional>

// 备用牌区
class StackController
{
public:
    StackController();

    void init(GameModel* gameModel, StackView* stackView, UndoManager* undoManager);
    void initView();

    // 处理备用牌堆点击
    void handleStackClick();

    // 更新UI
    void updateTrayDisplay(const CardModel& card);

private:
    GameModel* _gameModel;
    StackView* _stackView;
    UndoManager* _undoManager;
};
