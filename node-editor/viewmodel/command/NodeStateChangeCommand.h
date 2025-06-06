#pragma once

#include "viewmodel/node/BaseNodeDelegateModel.h"

class NodeStateChangeCommand : public QUndoCommand
{
public:
    NodeStateChangeCommand(BaseNodeDelegateModel* model,
                           const QJsonObject& oldState,
                           const QJsonObject& newState,
                           QUndoCommand* parent = nullptr);

    ~NodeStateChangeCommand() override = default;

    void undo() override;
    void redo() override;

private:
    BaseNodeDelegateModel* _model;
    QJsonObject _oldState;
    QJsonObject _newState;
};
