#pragma once

#include <QtNodes/NodeData>

#include <QString>
#include <QList>
#include <unordered_map>
#include <memory>      // For std::shared_ptr
#include <functional>  // For std::function (factory functions)
#include <optional>    // For returning optional values (alternative: pointers or special "invalid" values)

// Use explicit namespaces
using QtNodes::NodeDataType;
using QtNodes::NodeData;

/**
 * @brief Manages the registration and retrieval of custom NodeData types.
 *
 * This class stores information about available data types (NodeDataType)
 * and optionally factory functions to create instances of these types.
 */
class DataTypeRegistry
{
public:
    DataTypeRegistry() = default; // Default constructor

    // Prevent copying and assignment (typical for registries)
    DataTypeRegistry(const DataTypeRegistry&) = delete;
    DataTypeRegistry& operator=(const DataTypeRegistry&) = delete;

    // --- Singleton Accessor (using C++11+ thread-safe static initialization) ---
    /**
     * @brief Gets the singleton instance of the DataTypeRegistry.
     * The instance is created on the first call.
     */
    static DataTypeRegistry& instance();

    /**
     * @brief Registers a new data type and optionally a factory function.
     * @param type The NodeDataType struct describing the type (ID must be unique).
     * @param factory An optional function (e.g., lambda) that returns a std::shared_ptr<NodeData> of the specific type.
     * @return True if registration was successful (ID was new), false otherwise.
     */
    bool registerType(const NodeDataType& type,
                      std::function<std::shared_ptr<NodeData>()> factory = nullptr);

    /**
     * @brief Checks if a data type with the given ID is registered.
     * @param id The unique ID of the data type.
     * @return True if the type exists, false otherwise.
     */
    bool typeExists(const QString& id) const;

    /**
     * @brief Retrieves the NodeDataType struct for a given ID.
     * @param id The unique ID of the data type.
     * @return The NodeDataType struct. If the ID is not found, a special
     * "invalid" type is returned (ID = "invalid").
     */
    NodeDataType getType(const QString& id) const;

    /**
    * @brief Retrieves the NodeDataType struct for a given ID (as std::optional).
    * @param id The unique ID of the data type.
    * @return A std::optional<NodeDataType> containing the type if found,
    * or std::nullopt if not.
    */
    std::optional<NodeDataType> getTypeOpt(const QString& id) const;


    /**
     * @brief Gets a list of all registered data types.
     * @return A QList (or std::vector) containing all registered NodeDataType structs.
     */
    QList<NodeDataType> getAvailableTypes() const;

    /**
     * @brief Creates a new instance of a NodeData object for the given type ID.
     * Uses the registered factory function.
     * @param id The unique ID of the data type to create.
     * @return A std::shared_ptr<NodeData> to the new instance, or nullptr if
     * the ID doesn't exist or no factory function is registered.
     */
    std::shared_ptr<NodeData> createDataInstance(const QString& id) const;

private:
    // Stores the type definitions, indexed by ID
    std::unordered_map<QString, NodeDataType> _registeredTypes;

    // Stores the factory functions, indexed by ID
    std::unordered_map<QString, std::function<std::shared_ptr<NodeData>()>> _typeFactories;

    // A static "invalid" type for returning on failure
    static const NodeDataType _invalidType;
};
