#pragma once

#include "CustomNodeData.h"
#include <QJsonObject>
#include <QJsonValue>
#include <QDataStream>
#include <QByteArray>
#include <QVariant>

class ComplexData : public CustomNodeData {
    int     _value1;
    double  _value2;
    QString _value3;

public:
    // Static constant defining the data type identifier and display name.
    static inline const QtNodes::NodeDataType Type = {"complex", "Complex Data"};

    // Constructors
    ComplexData() : _value1(0), _value2(0.0), _value3() {}
    ComplexData(int v1, double v2, const QString& v3)
        : _value1(v1), _value2(v2), _value3(v3) {}

    ~ComplexData() override = default;

    // --- NodeData ---
    QtNodes::NodeDataType type() const override {
        return Type;
    }

    // --- CustomNodeData (as provided by user, can be enhanced) ---
    QString toString() const override {
        // A more meaningful string representation could be:
        // return QString("ComplexData(v1: %1, v2: %2, v3: '%3')").arg(_value1).arg(_value2).arg(_value3);
        return QString("v1: %1, v2: %2, v3: %3").arg(_value1).arg(_value2).arg(_value3);
    }

    bool fromString(const QString &s) override {
        // This would require a more robust parsing logic if needed.
        // For example, splitting the string and converting parts.
        // For now, keeping it simple.
        Q_UNUSED(s)
        return false; // Placeholder, implement parsing if needed
    }

    QVariant getValue() const override {
        // To make this truly useful for generic QVariant-based editors,
        // ComplexData itself should be registered as a metatype.
        // Q_DECLARE_METATYPE(ComplexData) in the header (outside class)
        // qRegisterMetaType<ComplexData>() in a .cpp file.
        // Then, you could do: return QVariant::fromValue(*this);
        // However, this requires ComplexData to be copy-constructible.
        // For now, returning an invalid QVariant as per the stub.
        return QVariant();
    }

    bool setValue(const QVariant &value) override {
        // Similar to getValue(), if ComplexData is a metatype:
        // if (value.canConvert<ComplexData>()) {
        //     *this = value.value<ComplexData>();
        //     return true;
        // }
        // return false;
        Q_UNUSED(value)
        return false; // Placeholder
    }

    // --- JSON Serialization ---
    QJsonValue toJsonValue() const override {
        QJsonObject jsonObj;
        jsonObj["value1"] = _value1;
        jsonObj["value2"] = _value2;
        jsonObj["value3"] = _value3;
        return QJsonValue(jsonObj); // Wrap the QJsonObject in a QJsonValue
    }

    bool fromJsonValue(const QJsonValue &jsonValue) override {
        if (!jsonValue.isObject()) {
            return false;
        }
        QJsonObject jsonObj = jsonValue.toObject();

        bool v1_ok = false;
        bool v2_ok = false;
        bool v3_ok = false;

        if (jsonObj.contains("value1") && (jsonObj["value1"].isDouble() || jsonObj["value1"].isString())) {
            // JSON numbers are doubles, convert to int carefully
            QVariant var1 = jsonObj["value1"].toVariant();
            int temp_v1 = var1.toInt(&v1_ok);
            if (v1_ok) _value1 = temp_v1;
        }

        if (jsonObj.contains("value2") && jsonObj["value2"].isDouble()) {
            _value2 = jsonObj["value2"].toDouble();
            v2_ok = true; // QJsonValue::toDouble doesn't have a bool* ok parameter
        }

        if (jsonObj.contains("value3") && jsonObj["value3"].isString()) {
            _value3 = jsonObj["value3"].toString();
            v3_ok = true;
        }

        return v1_ok && v2_ok && v3_ok; // All parts must be successfully parsed
    }

    // --- Binary Serialization ---
    QByteArray toBinary() const override {
        QByteArray byteArray;
        QDataStream stream(&byteArray, QIODevice::WriteOnly);
        stream.setVersion(QDataStream::Qt_5_15); // Or your desired Qt version for compatibility

        stream << _value1 << _value2 << _value3;

        if (stream.status() != QDataStream::Ok) {
            qWarning() << "Error during ComplexData binary serialization:" << stream.status();
            return {}; // Return an empty QByteArray on error
        }
        return byteArray;
    }

    bool fromBinary(const QByteArray &byteArray) override {
        if (byteArray.isEmpty()) {
            return false;
        }
        QDataStream stream(byteArray); // QIODevice::ReadOnly is implicit for const QByteArray
        stream.setVersion(QDataStream::Qt_5_15); // Match the version used for writing

        // Temporary variables to ensure atomicity
        int temp_v1;
        double temp_v2;
        QString temp_v3;

        stream >> temp_v1 >> temp_v2 >> temp_v3;

        if (stream.status() == QDataStream::Ok) {
            _value1 = temp_v1;
            _value2 = temp_v2;
            _value3 = temp_v3;
            return true;
        } else {
            qWarning() << "Error during ComplexData binary deserialization:" << stream.status();
            return false;
        }
    }

    
    int value1() const { return _value1; }
    void setValue1(int v) { _value1 = v; }

    double value2() const { return _value2; }
    void setValue2(double v) { _value2 = v; }

    const QString& value3() const { return _value3; }
    void setValue3(const QString& v) { _value3 = v; }
};