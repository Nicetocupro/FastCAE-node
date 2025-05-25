#pragma once

#include "view/node/BaseNodeDelegateModel.h"
#include "view/type/FloatData.hpp"
#include "view/type/IntData.hpp"
#include "view/type/StringData.hpp"

class exampleNode1 : public BaseNodeDelegateModel
{
    NODE_MODEL_NAME("2i1o")
public:
    bool captionVisible() const override { return false; }
    
    exampleNode1() : BaseNodeDelegateModel()
    {
        _inputPorts = {
            {"1", IntData::Type, 0},
            {"2", FloatData::Type, 0},
        };

        _outputPorts = {
            {"1", IntData::Type, 0},
        };

        initializeDataVectors();
    }

    void processInputs() override {}

	void onNodeContextMenu(QPointF const pos) override
    {
    	Q_UNUSED(pos);

    	QMenu contextMenu(nullptr);

    	// 1) 撤销 (Undo) Action
    	QAction *undoAction = contextMenu.addAction(QStringLiteral("撤销 (Undo)"));
    	undoAction->setEnabled(_undoStack.canUndo());
    	// 连接到 BaseNodeDelegateModel 的 undo 方法
    	connect(undoAction, &QAction::triggered, this, &BaseNodeDelegateModel::undo);

    	// 2) 重做 (Redo) Action
    	QAction *redoAction = contextMenu.addAction(QStringLiteral("重做 (Redo)"));
    	redoAction->setEnabled(_undoStack.canRedo());
    	// 连接到 BaseNodeDelegateModel 的 redo 方法
    	connect(redoAction, &QAction::triggered, this, &BaseNodeDelegateModel::redo);

    	contextMenu.exec(QCursor::pos());
    }
};
REGISTER_NODE_MODEL(exampleNode1, "example");