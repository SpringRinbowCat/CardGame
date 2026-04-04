#include "UndoManager.h"

UndoManager::UndoManager(int undoCount)
    : _undoModel(undoCount)
{
}

void UndoManager::recordPlayfieldToTray(const CardModel& movedCard, const CardModel& prevTrayCard)
{
    _pushRecord(UAT_PLAYFIELD_TO_TRAY, movedCard, prevTrayCard);
}

void UndoManager::recordStackToTray(const CardModel& movedCard, const CardModel& prevTrayCard)
{
    _pushRecord(UAT_STACK_TO_TRAY, movedCard, prevTrayCard);
}

bool UndoManager::canUndo() const
{
    return !_undoModel.undoStack.empty() && _undoModel.remainingUndoCount > 0;
}

UndoRecord UndoManager::popUndoRecord()
{
    UndoRecord record = _undoModel.undoStack.top();
    _undoModel.undoStack.pop();
    _undoModel.remainingUndoCount--;
    return record;
}

int UndoManager::getRemainingUndoCount() const
{
    return _undoModel.remainingUndoCount;
}

void UndoManager::clear()
{
    while (!_undoModel.undoStack.empty())
    {
        _undoModel.undoStack.pop();
    }
}

void UndoManager::_pushRecord(UndoActionType type, const CardModel& movedCard, const CardModel& prevTrayCard)
{
    UndoRecord record;
    record.type = type;
    record.movedCard = movedCard;
    record.prevTrayCard = prevTrayCard;
    _undoModel.undoStack.push(record);
}
