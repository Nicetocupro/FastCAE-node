#pragma once

#include "view/node/BaseNodeDelegateModel.h"
#include "view/type/FloatData.hpp"
#include "view/type/IntData.hpp"
#include "view/type/StringData.hpp"

class exampleNode2 : public BaseNodeDelegateModel
{
    NODE_MODEL_NAME("3i4o")
public:
    bool captionVisible() const override { return false; }
    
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
REGISTER_NODE_MODEL(exampleNode2, "example");