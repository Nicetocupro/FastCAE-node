#pragma once

#include "view/feature/InspectableFeature.h"
#include "view/node/BaseNodeDelegateModel.h"
#include "view/node/InspectableNodeModel.h"
#include "view/type/IntData.hpp"
#include "view/type/FloatData.hpp"
#include "view/type/StringData.hpp"
#include "view/widget/DroppableNodeWidget.h"

class DroppableDataNodeModel : public BaseNodeDelegateModel, InspectableFeature
{
    NODE_MODEL_NAME("DroppableDataTargetNode")

public:
    DroppableDataNodeModel() : InspectableFeature(this)
    {
        _nodeCaption = "Droppable Data Target";

        _inputPorts = {
            {"InInt", IntData::Type},
            {"InFlt", FloatData::Type},
            {"InStr", StringData::Type},
        };
        _outputPorts = {
            {"Out1", IntData::Type, 0},
            {"Out2", FloatData::Type, 0.0},
            {"Out3", StringData::Type, ""},
        };
        initializeDataVectors();
    }

    ~DroppableDataNodeModel() override = default;

    QWidget* embeddedWidget() override
    {
        if (!_widget) {
            _widget = new DroppableNodeWidget(this);
        }
        return _widget;
    }

    void onNodeDoubleClicked() override
    {
        showNodeInfoDialog();
    }

    // Override setInData to provide feedback or trigger UI updates if necessary
    void setInData(std::shared_ptr<NodeData> data, PortIndex portIndex) override
    {
        BaseNodeDelegateModel::setInData(data, portIndex); // Call base implementation

        // If the embedded widget needs to refresh its display after data changes:
        if (_widget)
        {
            DroppableNodeWidget* widget = qobject_cast<DroppableNodeWidget*>(_widget);
            if (widget)
            {
                widget->refreshAllDisplays();
            }
        }
    }

protected:
    void processInputs() override
    {
    }

private:
    QWidget* _widget = nullptr; // Cache the widget
};
REGISTER_NODE_MODEL(DroppableDataNodeModel, "example")
