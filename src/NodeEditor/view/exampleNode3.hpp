#pragma once

#include "BaseNodeDelegateModel.h"
#include "ImageDisplayFeature.h"
#include "FloatData.hpp"
#include "IntData.hpp"
#include "StringData.hpp"

class exampleNode3 : public BaseNodeDelegateModel, ImageDisplayFeature
{
public:
    QString caption() const override { return QStringLiteral("exampleNode3"); }

    bool captionVisible() const override { return false; }

    QString name() const override { return QStringLiteral("3i3o-image"); }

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