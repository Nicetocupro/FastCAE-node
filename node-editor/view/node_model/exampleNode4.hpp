#pragma once

#include "view/node/BaseNodeDelegateModel.h"
#include "view/node/InspectableNodeModel.h"
#include "view/type/FloatData.hpp"
#include "view/type/IntData.hpp"
#include "view/type/StringData.hpp"

class exampleNode4 : public InspectableNodeModel
{
    NODE_MODEL_NAME("show")
public:
    bool captionVisible() const override { return false; }
    
    exampleNode4() : InspectableNodeModel()
    {
        _inputPorts = {
            {"1", IntData::Type, 0},
            {"2", FloatData::Type, 0},
            {"3", StringData::Type, ""},
        };

        _outputPorts = {
            {"1", IntData::Type, 0},
            {"2", FloatData::Type, 0},
            {"3", StringData::Type, ""},
        };

        initializeDataVectors();
    }

    void processInputs() override
    {
        _outputData = _inputData;

        for (unsigned int i = 0; i < _outputPorts.size(); ++i)
            Q_EMIT dataUpdated(i);
    }

    void onNodeContextMenu(QPointF const pos) override
    {
        qDebug() << "onNodeContextMenu";
    }
};
REGISTER_NODE_MODEL(exampleNode4, "example");