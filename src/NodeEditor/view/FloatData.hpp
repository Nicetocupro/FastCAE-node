#pragma once

#include "CustomNodeData.hpp"

class FloatData : public CustomNodeData
{
    double _value = 0.0;

public:
    static inline const QtNodes::NodeDataType Type = {"float", "Float"};

    FloatData(double v = 0.0) : _value(v) {}
    ~FloatData() override = default;

    // --- NodeData ---
    QtNodes::NodeDataType type() const override { return Type; }

    // --- CustomNodeData ---
    QString toString() const override { return QString::number(_value); } // Consider precision
    bool fromString(const QString &s) override { bool ok; _value = s.toDouble(&ok); return ok; }
    QVariant getValue() const override { return _value; }
    bool setValue(const QVariant &value) override {
        if (value.canConvert<double>()) {
            _value = value.toDouble();
            return true;
        }
        return false;
    }

    // --- Specific Accessor ---
    double value() const { return _value; }
    void setValue(double v) { _value = v; }
};
