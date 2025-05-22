#pragma once

#include "CustomNodeData.h"

/**
 * @brief Concrete implementation of CustomNodeData for floating-point values (double).
 */
class FloatData : public CustomNodeData
{
    double _value = 0.0; // Internal storage for the float value

public:
    /**
     * @brief Static constant defining the data type identifier and display name.
     */
    static inline const QtNodes::NodeDataType Type = {"float", "Float"};

    /**
     * @brief Constructs a FloatData object.
     * @param v Initial value, defaults to 0.0.
     */
    FloatData(double v = 0.0) : _value(v) {}
    ~FloatData() override = default;

    // --- NodeData ---
    QtNodes::NodeDataType type() const override { return Type; }

    // --- CustomNodeData ---
    QString toString() const override { return QString::number(_value); }
    bool fromString(const QString &s) override { bool ok; _value = s.toDouble(&ok); return ok; }

    QVariant getValue() const override { return _value; }
    bool setValue(const QVariant &value) override {
        if (value.canConvert<double>()) {
            _value = value.toDouble();
            return true;
        }
        return false;
    }

    QJsonValue toJsonValue() const override {
        return QJsonValue(_value); // Directly convert double to QJsonValue
    }
    bool fromJsonValue(const QJsonValue &jsonValue) override {
        if (jsonValue.isDouble()) {
            _value = jsonValue.toDouble();
            return true;
        }
        return false;
    }

    QByteArray toBinary() const override {
        QByteArray byteArray;
        QDataStream stream(&byteArray, QIODevice::WriteOnly);
        stream << _value;
        if (stream.status() != QDataStream::Ok) return {}; // Return empty on error
        return byteArray;
    }
    bool fromBinary(const QByteArray &byteArray) override {
        if (byteArray.isEmpty()) return false;
        QDataStream stream(byteArray);
        stream >> _value;
        return stream.status() == QDataStream::Ok;
    }

    // --- Specific Accessor ---
    double value() const { return _value; }
    void setValue(double v) { _value = v; }
};

REGISTER_NODEDATA_TYPE(FloatData)