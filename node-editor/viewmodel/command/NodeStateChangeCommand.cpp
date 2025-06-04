#include "NodeStateChangeCommand.h"
#include <QtCore/QDebug>

NodeStateChangeCommand::NodeStateChangeCommand(BaseNodeDelegateModel* model,
                                               const QJsonObject& oldState,
                                               const QJsonObject& newState,
                                               QUndoCommand* parent)
    : QUndoCommand(parent), _model(model), _oldState(oldState), _newState(newState)
{
}

void NodeStateChangeCommand::undo()
{
    if (!_model) return;
    qDebug() << "NodeStateChangeCommand: Undoing to state:" << _oldState.value("caption").toString();
    _model->load(_oldState);
    Q_EMIT _model->nodeUpdated();
}

void NodeStateChangeCommand::redo()
{
    if (!_model) return;
    qDebug() << "NodeStateChangeCommand: Redoing to state:" << _newState.value("caption").toString();
    _model->load(_newState);
    Q_EMIT _model->nodeUpdated();
}
