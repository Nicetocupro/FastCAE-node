#pragma once

#include <QtNodes/NodeData>
#include <QString>
#include <QVariant> // Include QVariant

/**
 * @brief Abstract base class for node data, adding serialization/conversion.
 *
 * Inherits from QtNodes::NodeData and adds virtual functions for converting
 * the data to/from strings and QVariant, which can be useful for display,
 * editing, and persistence.
 */
class CustomNodeData : public QtNodes::NodeData
{
public:
    virtual ~CustomNodeData() = default;

    // --- Implement NodeData requirement ---
    // Concrete subclasses must implement: virtual NodeDataType type() const = 0;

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
    virtual bool fromString(const QString &s) = 0;

    /**
     * @brief Gets the underlying data as a QVariant.
     * @return The data wrapped in a QVariant.
     */
    virtual QVariant getValue() const = 0;

    /**
     * @brief Sets the underlying data from a QVariant.
     * @param value The QVariant containing the new data.
     * @return True if the variant contained a compatible type and was set, false otherwise.
     */
    virtual bool setValue(const QVariant &value) = 0;

    // Optional: Add methods for default values, constraints, etc.
    // virtual QVariant defaultValue() const { return QVariant(); }
};
