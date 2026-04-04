#pragma once

#include "CardModel.h"
#include <stack>

// 回退操作类型
enum UndoActionType
{
    UAT_STACK_TO_TRAY,
    UAT_PLAYFIELD_TO_TRAY
};

// 单次操作快照
struct UndoRecord
{
    UndoActionType type;
    CardModel movedCard;
    CardModel prevTrayCard;
};

// 回退数据
class UndoModel
{
public:
    std::stack<UndoRecord> undoStack;
    int remainingUndoCount;

    explicit UndoModel(int undoCount)
        : remainingUndoCount(undoCount)
    {}
};
