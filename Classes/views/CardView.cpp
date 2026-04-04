#include "CardView.h"
#include "configs/models/CardResConfig.h"

using namespace cocos2d;

// create + init工厂模式
CardView* CardView::create(const CardModel& model)
{
    CardView* view = new CardView();
    if (view && view->init(model))
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool CardView::init(const CardModel& model)
{
    if (!Node::init())
    {
        return false;
    }

    _cardId = model.id;
    _interactable = model.isFaceUp;

    _setupSprites(model);
    _setupTouchListener();

    setPosition(model.position);
    return true;
}

void CardView::_setupSprites(const CardModel& model)
{
    // 牌框底层，始终显示
    _cardFrame = Sprite::create(CardResConfig::getCardBackImagePath());
    addChild(_cardFrame, 0);

    // 牌背图案，覆盖状态显示
    _cardBack = Sprite::create(CardResConfig::getCardBackImagePath());
    _cardBack->setColor(Color3B(180, 180, 220));
    addChild(_cardBack, 1);

    // 牌面数字，翻开状态显示，放在左上角
    _cardFront = Sprite::create(CardResConfig::getSmallNumberImagePath(model.face, model.suit));
    _cardFront->setAnchorPoint(Vec2(0, 1));
    _cardFront->setPosition(Vec2(-_cardFrame->getContentSize().width * 0.4f,
                                  _cardFrame->getContentSize().height * 0.4f));
    addChild(_cardFront, 1);

    // 花色图标，放在中央
    _cardSuit = Sprite::create(CardResConfig::getSuitImagePath(model.suit));
    _cardSuit->setScale(0.6f);
    addChild(_cardSuit, 1);

    _cardFront->setVisible(model.isFaceUp);
    _cardSuit->setVisible(model.isFaceUp);
    _cardBack->setVisible(!model.isFaceUp);
}

void CardView::_setupTouchListener()
{
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [this](Touch* touch, Event* event) -> bool
    {
        if (!_interactable) return false;
        Vec2 localPos = convertTouchToNodeSpace(touch);
        return _cardBack->getBoundingBox().containsPoint(localPos);
    };

    listener->onTouchEnded = [this](Touch* touch, Event* event)
    {
        if (_onClickCallback)
        {
            _onClickCallback(_cardId);
        }
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void CardView::setOnClickCallback(const std::function<void(int)>& callback)
{
    _onClickCallback = callback;
}

void CardView::moveTo(const Vec2& targetPos, float duration, const std::function<void()>& onComplete)
{
    auto move = MoveTo::create(duration, targetPos);
    auto callback = CallFunc::create(onComplete);
    runAction(Sequence::create(move, callback, nullptr));
}

void CardView::setInteractable(bool interactable)
{
    _interactable = interactable;
}

void CardView::flipFaceUp()
{
    _cardFront->setVisible(true);
    _cardSuit->setVisible(true);
    _cardBack->setVisible(false);
    _interactable = true;
}

int CardView::getCardId() const
{
    return _cardId;
}
