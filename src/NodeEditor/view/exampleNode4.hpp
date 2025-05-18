#pragma once

#include "BaseNodeDelegateModel.h"
#include "InspectableNodeModel.h"
#include "FloatData.hpp"
#include "IntData.hpp"
#include "StringData.hpp"

class exampleNode4 : public InspectableNodeModel
{
public:
    QString caption() const override { return QStringLiteral("exampleNode4"); }

    bool captionVisible() const override { return false; }

    QString name() const override { return QStringLiteral("show"); }

    exampleNode4(std::shared_ptr<DataTypeRegistry> registry) : InspectableNodeModel(registry)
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

        this->_inputData;
        this->_outputData;
    }
    
};