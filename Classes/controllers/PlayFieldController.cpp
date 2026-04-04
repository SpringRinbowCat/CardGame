#include "PlayFieldController.h"
#include <algorithm>

// 牌的尺寸（根据 card_general.png 实际大小调整）
static const float kCardWidth  = 180.0f;
static const float kCardHeight = 250.0f;

PlayFieldController::PlayFieldController()
    : _gameModel(nullptr)
    , _playFieldView(nullptr)
    , _undoManager(nullptr)
{
}

void PlayFieldController::init(GameModel* gameModel, PlayFieldView* playFieldView, UndoManager* undoManager)
{
    _gameModel = gameModel;
    _playFieldView = playFieldView;
    _undoManager = undoManager;
}

void PlayFieldController::initView()
{
    // 初始化前先计算覆盖状态
    for (auto& card : _gameModel->playfieldCards)
    {
        card.isFaceUp = !_isCovered(card);
    }

    _playFieldView->initWithCards(_gameModel->playfieldCards);
    _playFieldView->setOnCardClickCallback([this](int cardId)
    {
        handleCardClick(cardId);
    });
}

void PlayFieldController::handleCardClick(int cardId)
{
    CardModel* card = _findCardById(cardId);
    if (!card || !card->isFaceUp) return;
    if (_isCovered(*card)) return;
    if (!_canMatch(*card)) return;

    _replaceTrayWithPlayFieldCard(cardId);
}

void PlayFieldController::refreshCoveredCards()
{
    _refreshCoveredCards();
}

bool PlayFieldController::_canMatch(const CardModel& card) const
{
    int diff = card.face - _gameModel->trayTopCard.face;
    return diff == 1 || diff == -1;
}

void PlayFieldController::_replaceTrayWithPlayFieldCard(int cardId)
{
    CardModel* card = _findCardById(cardId);
    if (!card) return;

    // 记录回退
    _undoManager->recordPlayfieldToTray(*card, _gameModel->trayTopCard);

    // 更新底牌数据
    _gameModel->trayTopCard = *card;

    // 从 playfieldCards 移除（移除后 _isCovered 判断才准确）
    auto& cards = _gameModel->playfieldCards;
    cards.erase(std::remove_if(cards.begin(), cards.end(),
        [cardId](const CardModel& c) { return c.id == cardId; }), cards.end());

    // 刷新覆盖状态（被删的牌移除后，下面的牌可能被解放）
    _refreshCoveredCards();

    // 通知 StackView 更新底牌显示
    if (_onTrayUpdatedCallback)
    {
        _onTrayUpdatedCallback(_gameModel->trayTopCard);
    }

    // 播放动画，结束后移除 View
    cocos2d::Vec2 trayPos = cocos2d::Vec2(810, 290);
    _playFieldView->playCardMoveToTray(cardId, trayPos, [this, cardId]()
    {
        _playFieldView->removeCard(cardId);
    });
}

bool PlayFieldController::_isCovered(const CardModel& card) const
{
    // 找到当前牌在 playfieldCards 中的 index
    int cardIndex = -1;
    for (int i = 0; i < (int)_gameModel->playfieldCards.size(); i++)
    {
        if (_gameModel->playfieldCards[i].id == card.id)
        {
            cardIndex = i;
            break;
        }
    }
    if (cardIndex == -1) return false;

    // index 更大的牌（靠后的）如果坐标重叠，则压在当前牌上面
    for (int i = cardIndex + 1; i < (int)_gameModel->playfieldCards.size(); i++)
    {
        const CardModel& other = _gameModel->playfieldCards[i];
        float dx = std::abs(other.position.x - card.position.x);
        float dy = std::abs(other.position.y - card.position.y);
        if (dx < kCardWidth && dy < kCardHeight)
        {
            return true;
        }
    }
    return false;
}

void PlayFieldController::_refreshCoveredCards()
{
    for (auto& card : _gameModel->playfieldCards)
    {
        bool covered = _isCovered(card);
        if (!covered && !card.isFaceUp)
        {
            card.isFaceUp = true;
            _playFieldView->flipCard(card.id);
        }
        else if (covered && card.isFaceUp)
        {
            card.isFaceUp = false;
            // 可选：通知 View 翻回覆盖状态
        }
    }
}

CardModel* PlayFieldController::_findCardById(int cardId)
{
    for (auto& card : _gameModel->playfieldCards)
    {
        if (card.id == cardId) return &card;
    }
    return nullptr;
}

void PlayFieldController::setOnTrayUpdatedCallback(const std::function<void(const CardModel&)>& callback)
{
    _onTrayUpdatedCallback = callback;
}
