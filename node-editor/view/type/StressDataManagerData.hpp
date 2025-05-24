#pragma once

#include "CustomNodeData.h"
#include <QDebug>

// Forward declaration of IStressDataManager
class IStressDataManager;

/**
 * @brief Concrete implementation of CustomNodeData for IStressDataManager* values.
 *
 * This class wraps an IStressDataManager* pointer. Serialization/deserialization
 * methods (toJsonValue, fromJsonValue, toBinary, fromBinary) are not supported
 * for raw pointers and will trigger an assertion.
 */
class StressDataManagerData : public CustomNodeData
{
    IStressDataManager* _value = nullptr; // Internal storage for the IStressDataManager* pointer

public:
    static inline const QtNodes::NodeDataType Type = {"stress_manager", "Stress Manager"};

    /**
     * @brief Constructs a StressDataManagerData object.
     * @param v Initial value, defaults to nullptr.
     */
    StressDataManagerData(IStressDataManager* v = nullptr) : _value(v) {}
    ~StressDataManagerData() override = default;

    // --- NodeData ---
    QtNodes::NodeDataType type() const override { return Type; }

    // --- CustomNodeData ---
	QString toString() const override {
    	if (_value) {
    		// Cast to quintptr for correct hexadecimal formatting
    		return QString("IStressDataManager* (0x%1)").arg(
				reinterpret_cast<quintptr>(_value),
				QT_POINTER_SIZE * 2, // Width of pointer (e.g., 8 for 64-bit, 4 for 32-bit)
				16,                  // Base 16 (hexadecimal)
				QLatin1Char('0')     // Pad with leading zeros
			);
    	}
    	return "IStressDataManager* (nullptr)";
    }
    bool fromString(const QString &s) override {
        // Not supported for setting a pointer from a string
        Q_ASSERT_X(false, "StressDataManagerData::fromString", "Setting IStressDataManager* from string is not supported.");
        return false;
    }

    QJsonValue toJsonValue() const override {
        Q_ASSERT_X(false, "StressDataManagerData::toJsonValue", "Serialization of IStressDataManager* to JSON is not supported.");
        return QJsonValue(); // Return null QJsonValue on assertion
    }

    bool fromJsonValue(const QJsonValue &jsonValue) override {
        Q_ASSERT_X(false, "StressDataManagerData::fromJsonValue", "Deserialization of IStressDataManager* from JSON is not supported.");
        Q_UNUSED(jsonValue); // To avoid unused parameter warning
        return false;
    }

    QByteArray toBinary() const override {
        Q_ASSERT_X(false, "StressDataManagerData::toBinary", "Serialization of IStressDataManager* to binary is not supported.");
        return QByteArray(); // Return empty QByteArray on assertion
    }

    bool fromBinary(const QByteArray &byteArray) override {
        Q_ASSERT_X(false, "StressDataManagerData::fromBinary", "Deserialization of IStressDataManager* from binary is not supported.");
        Q_UNUSED(byteArray); // To avoid unused parameter warning
        return false;
    }

    // --- Specific Accessor ---
    IStressDataManager* value() const { return _value; }
    void setValue(IStressDataManager* v) { _value = v; }
};

REGISTER_NODEDATA_TYPE(StressDataManagerData)
