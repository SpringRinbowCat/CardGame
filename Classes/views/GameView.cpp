#include "GameView.h"

using namespace cocos2d;

const float GameView::kStackAreaHeight = 580.0f;
const float GameView::kDesignWidth     = 1080.0f;
const float GameView::kDesignHeight    = 2080.0f;

GameView* GameView::create()
{
    GameView* view = new GameView();
    if (view && view->init())
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool GameView::init()
{
    if (!Scene::init()) return false;
    _setupLayout();
    _setupUndoButton();
    return true;
}

void GameView::_setupLayout()
{
    // 绿色背景
    auto bg = LayerColor::create(Color4B(34, 100, 34, 255));
    addChild(bg, -1);

    // StackView 放在底部
    _stackView = StackView::create();
    _stackView->setPosition(Vec2(0, 0));
    addChild(_stackView);

    // PlayFieldView 放在 StackView 上方
    _playFieldView = PlayFieldView::create();
    _playFieldView->setPosition(Vec2(0, kStackAreaHeight));
    addChild(_playFieldView);
}

void GameView::_setupUndoButton()
{
    auto undoBtn = MenuItemLabel::create(
        Label::createWithSystemFont("Undo", "Arial", 60),
        [this](Ref* sender)
        {
            if (_onUndoClickCallback)
            {
                _onUndoClickCallback();
            }
        }
    );
    undoBtn->setPosition(Vec2(kDesignWidth - 150, kStackAreaHeight / 2));

    auto menu = Menu::create(undoBtn, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu);
}

PlayFieldView* GameView::getPlayFieldView() const
{
    return _playFieldView;
}

StackView* GameView::getStackView() const
{
    return _stackView;
}

void GameView::setOnUndoClickCallback(const std::function<void()>& callback)
{
    _onUndoClickCallback = callback;
}
