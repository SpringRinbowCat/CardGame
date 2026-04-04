#include "StackView.h"
#include "configs/models/CardResConfig.h"

using namespace cocos2d;

// 布局常量：备用牌堆在左，底牌堆在右，垂直居中
const float StackView::kStackPileX  = 270.0f;
const float StackView::kTrayCardX   = 810.0f;
const float StackView::kAreaCenterY = 290.0f;  // 580 / 2

StackView* StackView::create()
{
    StackView* view = new StackView();
    if (view && view->init())
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool StackView::init()
{
    if (!Node::init()) return false;
    _stackPile = nullptr;
    _trayTopCardView = nullptr;
    _stackCountLabel = nullptr;
    _stackInteractable = true;
    return true;
}

void StackView::initWithTrayCard(const CardModel& trayCard)
{
    _setupStackPile();
    _setupTrayArea();
    updateTrayTopCard(trayCard);
}

void StackView::_setupStackPile()
{
    _stackPile = Sprite::create(CardResConfig::getCardBackImagePath());
    _stackPile->setPosition(Vec2(kStackPileX, kAreaCenterY));
    addChild(_stackPile);

    // 数量 label，显示在牌堆下方
    _stackCountLabel = Label::createWithSystemFont("", "Arial", 40);
    _stackCountLabel->setPosition(Vec2(kStackPileX, kAreaCenterY - 160));
    _stackCountLabel->setTextColor(Color4B::WHITE);
    addChild(_stackCountLabel);

    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [this](Touch* touch, Event* event) -> bool
    {
        if (!_stackInteractable) return false;
        Vec2 localPos = convertTouchToNodeSpace(touch);
        Rect box = _stackPile->getBoundingBox();
        return box.containsPoint(localPos);
    };

    listener->onTouchEnded = [this](Touch* touch, Event* event)
    {
        if (_onStackClickCallback)
        {
            _onStackClickCallback();
        }
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void StackView::_setupTrayArea()
{
    // 底牌堆区域背景（可选，用于视觉提示）
    auto bg = Sprite::create(CardResConfig::getCardBackImagePath());
    bg->setPosition(Vec2(kTrayCardX, kAreaCenterY));
    bg->setOpacity(80);
    addChild(bg);
}

void StackView::updateTrayTopCard(const CardModel& card)
{
    if (_trayTopCardView)
    {
        _trayTopCardView->removeFromParent();
    }
    _trayTopCardView = CardView::create(card);
    _trayTopCardView->setPosition(Vec2(kTrayCardX, kAreaCenterY));
    _trayTopCardView->setInteractable(false);
    addChild(_trayTopCardView);
}

void StackView::playStackToTray(const CardModel& newTrayCard, const std::function<void()>& onComplete)
{
    // 创建新牌从备用牌堆位置移动到底牌堆位置
    CardView* newCard = CardView::create(newTrayCard);
    newCard->setPosition(Vec2(kStackPileX, kAreaCenterY));
    addChild(newCard);

    newCard->moveTo(Vec2(kTrayCardX, kAreaCenterY), 0.2f, [this, newCard, newTrayCard, onComplete]()
    {
        newCard->removeFromParent();
        updateTrayTopCard(newTrayCard);
        if (onComplete) onComplete();
    });
}

cocos2d::Vec2 StackView::getTrayTopCardPosition() const
{
    return Vec2(kTrayCardX, kAreaCenterY);
}

void StackView::setOnStackClickCallback(const std::function<void()>& callback)
{
    _onStackClickCallback = callback;
}

void StackView::setStackInteractable(bool interactable)
{
    _stackInteractable = interactable;
    _stackPile->setOpacity(interactable ? 255 : 100);
}

void StackView::updateStackCount(int count)
{
    _stackCountLabel->setString(std::to_string(count));
    _stackPile->setVisible(count > 0);
}
