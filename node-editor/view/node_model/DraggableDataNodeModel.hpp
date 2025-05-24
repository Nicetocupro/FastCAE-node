#pragma once

#include "view/feature/InspectableFeature.h"
#include "view/node/BaseNodeDelegateModel.h"
#include "view/type/IntData.hpp"
#include "view/type/FloatData.hpp"
#include "view/type/StringData.hpp"
#include "view/widget/DraggableNodeWidget.h"

class DraggableDataNodeModel : public BaseNodeDelegateModel, InspectableFeature
{
    NODE_MODEL_NAME("DraggableDataSourceNode")

public:
    DraggableDataNodeModel() : InspectableFeature(this)
    {
        _nodeCaption = "Draggable Data Source";

        // Define output ports (inputs are not the focus for this node)
        _inputPorts = {
            // Not strictly needed for dragging out, but kept for consistency with user request
            {"In1", IntData::Type},
            {"In2", FloatData::Type},
            {"In3", StringData::Type},
        };
        _outputPorts = {
            {"OutInt", IntData::Type, 0}, // Name, Type, Default Value
            {"OutFlt", FloatData::Type, 0.0},
            {"OutStr", StringData::Type, ""},
        };
        initializeDataVectors(); // This will size _inputData and _outputData

        // Initialize output data with default values so there's something to "drag" conceptually
        // or if the drag operation actually serialized data.
        if (_outputData.size() > 0 && _outputPorts.size() > 0 && _outputData[0] == nullptr)
             _outputData[0] = std::make_shared<IntData>(0);
        if (_outputData.size() > 1 && _outputPorts.size() > 1 && _outputData[1] == nullptr)
             _outputData[1] = std::make_shared<FloatData>(0.0);
        if (_outputData.size() > 2 && _outputPorts.size() > 2 && _outputData[2] == nullptr)
             _outputData[2] = std::make_shared<StringData>("");
    }

    ~DraggableDataNodeModel() override = default;

    QWidget* embeddedWidget() override
    {
        if (!_widget) {
            _widget = new DraggableNodeWidget(this);
        }
        return _widget;
    }

    void onNodeDoubleClicked() override
    {
        showNodeInfoDialog();
    }

protected:
    void processInputs() override
    {
        
    }

private:
    QWidget* _widget = nullptr; // Cache the widget
};
REGISTER_NODE_MODEL(DraggableDataNodeModel, "example")
