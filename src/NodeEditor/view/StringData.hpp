#pragma once

#include "CustomNodeData.hpp"
#include <QString>

class StringData : public CustomNodeData
{
    QString _value;

public:
    static inline const QtNodes::NodeDataType Type = {"string", "String"};

    StringData(QString v = QString()) : _value(std::move(v)) {}
    ~StringData() override = default;

    // --- NodeData ---
    QtNodes::NodeDataType type() const override { return Type; }

    // --- CustomNodeData ---
    QString toString() const override { return _value; }
    bool fromString(const QString &s) override { _value = s; return true; }
    QVariant getValue() const override { return _value; }
    bool setValue(const QVariant &value) override {
        if (value.canConvert<QString>()) { // Allow conversion if possible
            _value = value.toString();
            return true;
        }
        return false;
    }

    // --- Specific Accessor ---
    const QString& value() const { return _value; }
    void setValue(const QString& v) { _value = v; }
};

// const QtNodes::NodeDataType StringData::Type = {"string", "String"};
