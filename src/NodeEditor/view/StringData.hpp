#pragma once

#include "CustomNodeData.h"
#include <QString>

/**
 * @brief Concrete implementation of CustomNodeData for string values (QString).
 */
class StringData : public CustomNodeData
{
    QString _value; // Internal storage for the string value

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
        if (value.canConvert<QString>()) {
            _value = value.toString();
            return true;
        }
        return false;
    }

    QJsonValue toJsonValue() const override {
        return QJsonValue(_value); // Directly convert QString to QJsonValue
    }
    bool fromJsonValue(const QJsonValue &jsonValue) override {
        if (jsonValue.isString()) {
            _value = jsonValue.toString();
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
    const QString& value() const { return _value; }
    void setValue(const QString& v) { _value = v; }
    void setValue(QString&& v) { _value = std::move(v); }
};

REGISTER_NODEDATA_TYPE(StringData)