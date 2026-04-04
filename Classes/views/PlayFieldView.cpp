#include "PlayFieldView.h"

using namespace cocos2d;

PlayFieldView* PlayFieldView::create()
{
    PlayFieldView* view = new PlayFieldView();
    if (view && view->init())
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool PlayFieldView::init()
{
    return Node::init();
}

void PlayFieldView::initWithCards(const std::vector<CardModel>& cards)
{
    for (const auto& model : cards)
    {
        CardView* cardView = CardView::create(model);
        cardView->setOnClickCallback([this](int cardId)
        {
            if (_onCardClickCallback)
            {
                _onCardClickCallback(cardId);
            }
        });
        _cardViews[model.id] = cardView;
        addChild(cardView);
    }
}

void PlayFieldView::playCardMoveToTray(int cardId, const Vec2& trayPos, const std::function<void()>& onComplete)
{
    auto it = _cardViews.find(cardId);
    if (it == _cardViews.end()) return;

    CardView* cardView = it->second;
    cardView->setInteractable(false);
    cardView->moveTo(trayPos, 0.2f, onComplete);
}

void PlayFieldView::flipCard(int cardId)
{
    auto it = _cardViews.find(cardId);
    if (it == _cardViews.end()) return;
    it->second->flipFaceUp();
}

void PlayFieldView::removeCard(int cardId)
{
    auto it = _cardViews.find(cardId);
    if (it == _cardViews.end()) return;
    it->second->removeFromParent();
    _cardViews.erase(it);
}

void PlayFieldView::addCardBack(const CardModel& model)
{
    CardView* cardView = CardView::create(model);
    cardView->setOnClickCallback([this](int cardId)
    {
        if (_onCardClickCallback)
        {
            _onCardClickCallback(cardId);
        }
    });
    _cardViews[model.id] = cardView;
    addChild(cardView);
}

void PlayFieldView::setOnCardClickCallback(const std::function<void(int)>& callback)
{
    _onCardClickCallback = callback;
}
