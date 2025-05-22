#pragma once

#include "CustomNodeData.h"

/**
 * @brief Concrete implementation of CustomNodeData for integer values.
 */
class IntData : public CustomNodeData
{
    int _value = 0; // Internal storage for the integer value

public:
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

    QJsonValue toJsonValue() const override {
        return QJsonValue(_value); // Directly convert int to QJsonValue
    }
    
    bool fromJsonValue(const QJsonValue &jsonValue) override {
        if (jsonValue.isDouble() || jsonValue.isString()) { // Accept numbers or strings that can be numbers
            QVariant variantValue = jsonValue.toVariant(); // Convert QJsonValue to QVariant
            bool conversionOk = false;
            int intValue = variantValue.toInt(&conversionOk); // Use QVariant::toInt(bool*)

            if (conversionOk) {
                _value = intValue;
                return true;
            }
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
    int value() const { return _value; }
    void setValue(int v) { _value = v; }
};

REGISTER_NODEDATA_TYPE(IntData)