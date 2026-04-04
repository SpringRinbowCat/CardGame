#include "StackController.h"

StackController::StackController()
    : _gameModel(nullptr)
    , _stackView(nullptr)
    , _undoManager(nullptr)
{
}

void StackController::init(GameModel* gameModel, StackView* stackView, UndoManager* undoManager)
{
    _gameModel = gameModel;
    _stackView = stackView;
    _undoManager = undoManager;
}

void StackController::initView()
{
    _stackView->initWithTrayCard(_gameModel->trayTopCard);
    _stackView->updateStackCount((int)_gameModel->stackCards.size());
    _stackView->setOnStackClickCallback([this]()
    {
        handleStackClick();
    });
}

void StackController::handleStackClick()
{
    if (_gameModel->stackCards.empty())
    {
        _stackView->setStackInteractable(false);
        return;
    }

    // 取出备用牌堆顶部牌
    CardModel newTrayCard = _gameModel->stackCards.back();
    newTrayCard.isFaceUp = true;

    // 记录回退
    _undoManager->recordStackToTray(newTrayCard, _gameModel->trayTopCard);

    // 更新数据
    _gameModel->trayTopCard = newTrayCard;
    _gameModel->stackCards.pop_back();

    // 备用牌耗尽时禁用点击
    if (_gameModel->stackCards.empty())
    {
        _stackView->setStackInteractable(false);
    }

    _stackView->updateStackCount((int)_gameModel->stackCards.size());
    _stackView->playStackToTray(newTrayCard, nullptr);
}

void StackController::updateTrayDisplay(const CardModel& card)
{
    _stackView->updateTrayTopCard(card);
}
