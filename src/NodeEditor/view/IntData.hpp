#pragma once

#include "CustomNodeData.hpp"

class IntData : public CustomNodeData
{
    int _value = 0;

public:
    // Define the unique data type {id, display name}
    static inline const QtNodes::NodeDataType Type = {"int", "Integer"};

    IntData(int v = 0) : _value(v) {}
    ~IntData() override = default;

    // --- NodeData ---
    QtNodes::NodeDataType type() const override { return Type; }

    // --- CustomNodeData ---
    QString toString() const override { return QString::number(_value); }
    bool fromString(const QString &s) override { bool ok; _value = s.toInt(&ok); return ok; }
    QVariant getValue() const override { return _value; }
    bool setValue(const QVariant &value) override {
        if (value.canConvert<int>()) {
            _value = value.toInt();
            return true;
        }
        return false;
    }

    // --- Specific Accessor ---
    int value() const { return _value; }
    void setValue(int v) { _value = v; }
};