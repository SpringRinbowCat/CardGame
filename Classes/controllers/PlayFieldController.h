#pragma once

#include "models/GameModel.h"
#include "views/PlayFieldView.h"
#include "managers/UndoManager.h"
#include <functional>

// 主牌区
class PlayFieldController
{
public:
    PlayFieldController();

    void init(GameModel* gameModel, PlayFieldView* playFieldView, UndoManager* undoManager);
    void initView();

    // 处理桌面牌点击
    void handleCardClick(int cardId);

    // 回退后刷新覆盖状态
    void refreshCoveredCards();

    // 注册底牌堆更新回调（通知 StackController 更新底牌显示）
    void setOnTrayUpdatedCallback(const std::function<void(const CardModel&)>& callback);

private:
    // 检查点数
    bool _canMatch(const CardModel& card) const;

    // 检查一张牌是否被其他牌覆盖（y值更高的牌压在上面）
    bool _isCovered(const CardModel& card) const;

    // 消除后刷新所有牌的覆盖状态
    void _refreshCoveredCards();

    // 执行替换
    void _replaceTrayWithPlayFieldCard(int cardId);

    // 在场景里查询card
    CardModel* _findCardById(int cardId);

    GameModel* _gameModel;
    PlayFieldView* _playFieldView;
    UndoManager* _undoManager;
    std::function<void(const CardModel&)> _onTrayUpdatedCallback;
};
