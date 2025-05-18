#pragma once

#include "BaseNodeDelegateModel.h"
#include "FloatData.hpp"
#include "IntData.hpp"
#include "StringData.hpp"

class exampleNode1 : public BaseNodeDelegateModel
{
public:
    QString caption() const override { return QStringLiteral("exampleNode1"); }

    bool captionVisible() const override { return false; }

    QString name() const override { return QStringLiteral("2i1o"); }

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
};