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
};
REGISTER_NODE_MODEL(exampleNode1, "example");