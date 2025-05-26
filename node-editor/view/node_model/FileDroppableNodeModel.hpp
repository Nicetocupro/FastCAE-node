#pragma once

#include "view/node/BaseNodeDelegateModel.h"

// Include the data types for the input ports
#include "view/type/StringData.hpp"
#include "view/type/IntData.hpp"
#include "view/type/FloatData.hpp"
#include "view/widget/FileDroppableNodeWidget.h"

class FileDroppableNodeModel : public BaseNodeDelegateModel
{
    NODE_MODEL_NAME("FileDroppableNode")

public:
    FileDroppableNodeModel()
    {
        _nodeCaption = "File Drop Target Node";

        _inputPorts = {
            {"In String", StringData::Type, ""},
            {"In Integer", IntData::Type, 0},
            {"In Float", FloatData::Type, 0.0},
        };

        _outputPorts = {
            {"Out String", StringData::Type, ""},
            {"Out Int", IntData::Type, 0},
            {"Out Float", FloatData::Type, 0.0},
        };

        initializeDataVectors();
    }

    ~FileDroppableNodeModel() override = default;

    QWidget* embeddedWidget() override
    {
        if (!_widget)
        {
            _widget = new FileDroppableNodeWidget(this);
        }
        return _widget;
    }

    // Override setInData to provide feedback or trigger UI updates if necessary
    void setInData(std::shared_ptr<NodeData> data, PortIndex portIndex) override
    {
        BaseNodeDelegateModel::setInData(data, portIndex); // Call base implementation

        // If the embedded widget needs to refresh its display after data changes:
        if (_widget)
        {
            FileDroppableNodeWidget* fileWidget = qobject_cast<FileDroppableNodeWidget*>(_widget);
            if (fileWidget)
            {
                fileWidget->refreshAllDisplays();
            }
        }
    }

protected:
    void processInputs() override
    {
    }

private:
    QWidget* _widget = nullptr; // Cache the embedded widget
};
REGISTER_NODE_MODEL(FileDroppableNodeModel, "example")