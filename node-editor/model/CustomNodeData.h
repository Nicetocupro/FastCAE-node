#pragma once

#include "viewmodel/registry/DataTypesRegistration.h"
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
 * the data to/from strings, QJsonValue, and binary QByteArray.
 */
class CustomNodeData : public QtNodes::NodeData
{
public:
    /**
     * @brief Default virtual destructor.
     */
    virtual ~CustomNodeData() override = default;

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

	/**
     * @brief Checks if the given QMimeData contains a CustomNodeData type ID.
     * This is useful for a quick initial check during drag and drop events.
     * @param mimeData The QMimeData object to inspect.
     * @return True if the MIME data has the format indicating a CustomNodeData type ID, false otherwise.
     */
    static bool containsCustomNodeDataType(const QMimeData* mimeData);

	/**
	 * @brief Checks if the given QMimeData contains a CustomNodeData type ID and if that ID matches the expected type ID.
	 * @param mimeData A pointer to the QMimeData object to inspect.
	 * @param expectedTypeId The QString representing the expected type ID for the data.
	 * @return True if the MIME data has the format indicating a CustomNodeData type ID and the ID matches `expectedTypeId`, false otherwise.
	 */
	static bool containsExceptedNodeDataType(const QMimeData* mimeData, const QString& expectedTypeId);

    /**
     * @brief Attempts to create and populate a CustomNodeData instance from QMimeData,
     * additionally checking if the dragged data's type ID matches an expected type ID.
     *
     * This method combines type checking with data deserialization.
     *
     * @param mimeData The QMimeData object containing the serialized node data.
     * @param expectedTypeId The QString representing the expected type ID for the data.
     * @return A std::shared_ptr<CustomNodeData> to the newly created and populated instance
     * if the type matches and deserialization is successful; otherwise, nullptr.
     */
    static std::shared_ptr<CustomNodeData> createFromMimeDataIfTypeMatches(
        const QMimeData* mimeData, const QString& expectedTypeId);
};
