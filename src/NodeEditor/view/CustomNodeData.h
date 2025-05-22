#pragma once

#include "DataTypesRegistration.h"
#include <QtNodes/NodeData>
#include <QString>
#include <QVariant>
#include <QJsonValue>
#include <QDataStream>
#include <QByteArray>
#include <QMetaType>
#include <QMimeData>

/**
 * @brief Abstract base class for node data, adding serialization/conversion.
 *
 * Inherits from QtNodes::NodeData and adds virtual functions for converting
 * the data to/from strings, QVariant, QJsonValue, and binary QByteArray.
 */
class CustomNodeData : public QtNodes::NodeData
{
public:
    /**
     * @brief Default virtual destructor.
     */
    virtual ~CustomNodeData() = default;

    // --- NodeData requirement implementation ---
    virtual NodeDataType type() const = 0;

    // --- Custom conversion/access functions ---

    /**
     * @brief Converts the internal data to a string representation.
     * @return String representation of the data.
     */
    virtual QString toString() const = 0;

    /**
     * @brief Attempts to set the internal data from a string representation.
     * @param s The string to parse.
     * @return True if parsing and setting the value was successful, false otherwise.
     */
    virtual bool fromString(const QString& s) = 0;

    /**
     * @brief Gets the underlying data as a QVariant.
     * This is useful for generic operations where the specific data type
     * might not be known at compile time but can be handled via the QVariant system.
     * @return The data wrapped in a QVariant.
     */
    virtual QVariant getValue() const = 0;

    /**
     * @brief Sets the underlying data from a QVariant.
     * Accepts a QVariant that should contain the specific data type (e.g., double for FloatData)
     * or a type that can be converted to it.
     * @param value The QVariant containing the new data.
     * @return True if the variant contained a compatible type and was set, false otherwise.
     */
    virtual bool setValue(const QVariant& value) = 0;

    /**
     * @brief Converts the internal data into a QJsonValue.
     * For simple types, this will be a QJsonValue holding the primitive.
     * For complex types, this might be a QJsonValue holding a QJsonObject or QJsonArray.
     * @return A QJsonValue representing the data.
     */
    virtual QJsonValue toJsonValue() const = 0;

    /**
     * @brief Sets the internal data from a QJsonValue.
     * @param jsonValue The QJsonValue from which to load the data.
     * The implementation should check jsonValue.type() to parse correctly.
     * @return True if loading and setting the data was successful, false otherwise.
     */
    virtual bool fromJsonValue(const QJsonValue& jsonValue) = 0;

    /**
     * @brief Serializes the internal data into a QByteArray.
     * @return QByteArray containing the serialized data. An empty QByteArray indicates failure.
     */
    virtual QByteArray toBinary() const = 0;

    /**
     * @brief Deserializes the internal data from a QByteArray.
     * @param byteArray The QByteArray containing the serialized data.
     * @return True if deserialization was successful, false otherwise.
     */
    virtual bool fromBinary(const QByteArray& byteArray) = 0;

    /**
     * @brief Creates a QMimeData object representing this node data for drag and drop,
     * using the custom toBinary() method for data representation.
     *
     * The QMimeData will contain:
     * 1. The type ID (using MIME_TYPE_KEY_TYPEID).
     * 2. The type name (optional, using MIME_TYPE_KEY_TYPENAME).
     * 3. The custom binary representation of the data (using MIME_TYPE_KEY_BINARY_VALUE).
     *
     * @return A pointer to a new QMimeData object. The caller (or QDrag) is responsible
     * for deleting this object. Returns nullptr if toBinary() fails or returns an empty array
     * that is considered invalid for dragging.
     */
    virtual QMimeData* toMimeData() const;

    /**
     * @brief Creates a CustomNodeData instance from QMimeData using custom binary deserialization.
     *
     * This static method attempts to:
     * 1. Extract the type ID from the MIME data.
     * 2. Create an instance of that data type using DataTypeRegistry.
     * 3. Extract the custom binary data (QByteArray) from the MIME data.
     * 4. Populate the new CustomNodeData instance using its fromBinary(QByteArray) method.
     *
     * @param mimeData A pointer to the QMimeData object to parse.
     * @return A std::shared_ptr<CustomNodeData> to the newly created and populated instance.
     * Returns nullptr if parsing fails at any step.
     */
    static std::shared_ptr<CustomNodeData> createFromMimeData(const QMimeData* mimeData);
};
