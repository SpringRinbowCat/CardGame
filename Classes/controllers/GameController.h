#pragma once

#include "models/GameModel.h"
#include "views/GameView.h"
#include "controllers/PlayFieldController.h"
#include "controllers/StackController.h"
#include "managers/UndoManager.h"

/**
 * GameController - 游戏主控制器
 * 负责游戏初始化，协调所有子控制器
 */
class GameController
{
public:
    GameController();

    // 启动游戏，传入关卡 id 和父节点
    void startGame(int levelId, cocos2d::Node* parent);

    // 处理回退按钮点击
    void handleUndo();

private:
    void _initControllers();
    void _initViews();
    void _setupCallbacks();

    GameModel _gameModel;
    GameView* _gameView;
    PlayFieldController _playFieldController;
    StackController _stackController;
    UndoManager _undoManager;
};
