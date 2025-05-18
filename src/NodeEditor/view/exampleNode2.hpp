#pragma once

#include "BaseNodeDelegateModel.h"
#include "FloatData.hpp"
#include "IntData.hpp"
#include "StringData.hpp"

class exampleNode2 : public BaseNodeDelegateModel
{
public:
    QString caption() const override { return QStringLiteral("exampleNode2"); }

    bool captionVisible() const override { return false; }

    QString name() const override { return QStringLiteral("3i4o"); }

    exampleNode2() : BaseNodeDelegateModel()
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
            {"4", StringData::Type, ""},
        };

        initializeDataVectors();
    }

    void processInputs() override {}
};