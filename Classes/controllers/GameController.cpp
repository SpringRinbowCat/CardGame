#include "GameController.h"
#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h"

GameController::GameController()
    : _gameView(nullptr)
    , _undoManager(5)
{
}

void GameController::startGame(int levelId, cocos2d::Node* parent)
{
    // 1. 加载关卡配置
    LevelConfig config = LevelConfigLoader::loadLevelConfig(levelId);

    // 2. 生成运行时数据
    _gameModel = GameModelFromLevelGenerator::generateGameModel(config);

    // 3. 创建场景视图
    _gameView = GameView::create();
    parent->addChild(_gameView);

    // 4. 初始化子控制器
    _initControllers();

    // 5. 初始化视图
    _initViews();

    // 6. 绑定回调
    _setupCallbacks();
}

void GameController::_initControllers()
{
    _playFieldController.init(&_gameModel, _gameView->getPlayFieldView(), &_undoManager);
    _stackController.init(&_gameModel, _gameView->getStackView(), &_undoManager);
}

void GameController::_initViews()
{
    _playFieldController.initView();
    _stackController.initView();

    _gameView->setOnUndoClickCallback([this]()
    {
        handleUndo();
    });
}

void GameController::_setupCallbacks()
{
    // PlayFieldController 消除牌后通知 StackController 更新底牌显示
    _playFieldController.setOnTrayUpdatedCallback([this](const CardModel& card)
    {
        _stackController.updateTrayDisplay(card);
    });
}

void GameController::handleUndo()
{
    if (!_undoManager.canUndo()) return;

    UndoRecord record = _undoManager.popUndoRecord();

    // 还原 GameModel 数据
    _gameModel.trayTopCard = record.prevTrayCard;

    if (record.type == UAT_PLAYFIELD_TO_TRAY)
    {
        // 把牌加回 playfieldCards（消除时已 erase，需要 push_back）
        _gameModel.playfieldCards.push_back(record.movedCard);

        // 刷新覆盖状态
        _playFieldController.refreshCoveredCards();

        // 重新创建 CardView 加回主牌区原位
        _gameView->getPlayFieldView()->addCardBack(record.movedCard);
    }
    else if (record.type == UAT_STACK_TO_TRAY)
    {
        // 把牌放回备用牌堆
        _gameModel.stackCards.push_back(record.movedCard);
        _gameView->getStackView()->setStackInteractable(true);
        _gameView->getStackView()->updateStackCount((int)_gameModel.stackCards.size());
    }

    // 更新底牌堆显示
    _stackController.updateTrayDisplay(_gameModel.trayTopCard);
}
