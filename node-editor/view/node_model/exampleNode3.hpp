#pragma once

#include "view/node/BaseNodeDelegateModel.h"
#include "view/feature/ImageDisplayFeature.h"
#include "view/type/FloatData.hpp"
#include "view/type/IntData.hpp"
#include "view/type/StringData.hpp"

class exampleNode3 : public BaseNodeDelegateModel, ImageDisplayFeature
{
    NODE_MODEL_NAME("3i3o-image")
public:
    bool captionVisible() const override { return false; }

    virtual bool resizable() const override
    {
        return true;
    }

    exampleNode3() : BaseNodeDelegateModel(), ImageDisplayFeature()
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
        initializeFeatures();
    }

    void initializeFeatures()
    {
        // Calls are safe here because the object is fully constructed
        setImageVisible(true);
        setImagePath(":/MyNode/terminal.png");

        // Install event filter here, after label is potentially created
        if (_imageLabel) {
            _imageLabel->installEventFilter(this);
        }
    }

    void processInputs() override {}

    QWidget* embeddedWidget() override
    {
        // Get the QLabel managed by ImageDisplayFeature.
        QLabel* label = getImageWidget();

        // Return the label if it exists and the image should be visible.
        if (label && isImageVisible()) {
            return label;
        }

        // Otherwise, return the base class's widget (usually nullptr).
        return BaseNodeDelegateModel::embeddedWidget();
    }

    bool eventFilter(QObject* object, QEvent* event) override
    {
        // 首先尝试让 ImageDisplayFeature 处理事件（特别是针对 _imageLabel 的 Resize 事件）
        if (handleImageEventFilter(object, event)) {
            return true; // 事件已被 Image Feature 处理
        }

        // 如果 Image Feature 没有处理，则传递给基类的事件过滤器
        return BaseNodeDelegateModel::eventFilter(object, event);
    }
};
REGISTER_NODE_MODEL(exampleNode3, "example");