#pragma once

#include "models/UndoModel.h"

class UndoManager
{
public:
    explicit UndoManager(int undoCount);

    // 主牌区牌移至底牌
    void recordPlayfieldToTray(const CardModel& movedCard, const CardModel& prevTrayCard);

    // 备用牌堆翻牌
    void recordStackToTray(const CardModel& movedCard, const CardModel& prevTrayCard);

    // 是否可回退
    bool canUndo() const;

    // 回退操作
    UndoRecord popUndoRecord();

    // 回退次数
    int getRemainingUndoCount() const;

    // 清空所有记录
    void clear();

private:
    UndoModel _undoModel;
	// 记录回退操作
    void _pushRecord(UndoActionType type, const CardModel& movedCard, const CardModel& prevTrayCard);
};
