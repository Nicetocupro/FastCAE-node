#pragma once

#include "BaseNodeDelegateModel.h"
#include <QtCore/QDebug>

class exampleNode5 : public BaseNodeDelegateModel
{
    NODE_MODEL_NAME("change caption")
public:
    exampleNode5() : BaseNodeDelegateModel()
    {
        _nodeCaption = QStringLiteral("原始标题");
        _clickCount = 0;
        initializeDataVectors();
    }

    void processInputs() override
    {
    }

    void onNodeDoubleClicked() override
    {
        _clickCount++;
        setNodeCaption(QString(QStringLiteral("标题 caption{%1}")).arg(_clickCount));

        qDebug() << "Node" << name() << "double clicked. Caption updated to:" << _nodeCaption;
    }

    void onNodeContextMenu(QPointF const pos) override
    {
        _clickCount--;
        setNodeCaption(QString(QStringLiteral("标题 caption{%1}")).arg(_clickCount));

        qDebug() << "Node" << name() << "context menu. Caption updated to:" << _nodeCaption;
    }

private:
    int _clickCount; // Member variable to store the click count
};
REGISTER_NODE_MODEL(exampleNode5, "example");