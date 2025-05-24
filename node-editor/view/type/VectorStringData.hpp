#pragma once

#include "CustomNodeData.h"

#include <QJsonArray>
#include <vector>
#include <QStringList>

/**
 * @brief Concrete implementation of CustomNodeData for std::vector<std::string> values.
 */
class VectorStringData : public CustomNodeData
{
    std::vector<std::string> _value; // Internal storage for the vector of strings

public:
    static inline const QtNodes::NodeDataType Type = {"vector string", "VectorString"};

    VectorStringData(std::vector<std::string> v = {}) : _value(std::move(v)) {}
    ~VectorStringData() override = default;

    // --- NodeData ---
    QtNodes::NodeDataType type() const override { return Type; }

    // --- CustomNodeData ---
    QString toString() const override {
        QStringList ql;
        for (const auto& s : _value) {
            ql.append(QString::fromStdString(s));
        }
        return ql.join(", "); // Join with a comma and space for display
    }

    bool fromString(const QString &s) override {
        // Simple parsing: split by comma and space, trim whitespace
        QStringList ql = s.split(", ", Qt::SkipEmptyParts);
        _value.clear();
        for (const auto& qs : ql) {
            _value.push_back(qs.trimmed().toStdString());
        }
        return true; // Always return true for now, can add more robust validation
    }

    QJsonValue toJsonValue() const override {
        QJsonArray jsonArray;
        for (const auto& s : _value) {
            jsonArray.append(QString::fromStdString(s));
        }
        return jsonArray;
    }

    bool fromJsonValue(const QJsonValue &jsonValue) override {
        if (jsonValue.isArray()) {
            QJsonArray jsonArray = jsonValue.toArray();
            _value.clear();
            for (const QJsonValue& item : jsonArray) {
                if (item.isString()) {
                    _value.push_back(item.toString().toStdString());
                } else {
                    return false; // All elements must be strings
                }
            }
            return true;
        }
        return false;
    }

    QByteArray toBinary() const override {
        QByteArray byteArray;
        QDataStream stream(&byteArray, QIODevice::WriteOnly);
        // Write the size of the vector first
        stream << static_cast<quint32>(_value.size());
        // Then write each string
        for (const auto& s : _value) {
            stream << QString::fromStdString(s);
        }
        if (stream.status() != QDataStream::Ok) return {};
        return byteArray;
    }

    bool fromBinary(const QByteArray &byteArray) override {
        if (byteArray.isEmpty()) return false;
        QDataStream stream(byteArray);
        _value.clear();
        quint32 size;
        stream >> size; // Read the size
        if (stream.status() != QDataStream::Ok) return false;

        _value.reserve(size); // Pre-allocate memory
        for (quint32 i = 0; i < size; ++i) {
            QString qs;
            stream >> qs;
            if (stream.status() != QDataStream::Ok) {
                _value.clear(); // Clear partially read data
                return false;
            }
            _value.push_back(qs.toStdString());
        }
        return stream.status() == QDataStream::Ok;
    }

    // --- Specific Accessor ---
    const std::vector<std::string>& value() const { return _value; }
    void setValue(const std::vector<std::string>& v) { _value = v; }
    void setValue(std::vector<std::string>&& v) { _value = std::move(v); }
};

REGISTER_NODEDATA_TYPE(VectorStringData)
