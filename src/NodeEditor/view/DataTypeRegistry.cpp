#include "DataTypeRegistry.h"
#include <QDebug>
#include <algorithm>

// Definition of the static invalid type
const NodeDataType DataTypeRegistry::_invalidType = {"invalid", "Invalid/Unknown"};

// Singleton Implementation (Magic Statics)
DataTypeRegistry& DataTypeRegistry::instance()
{
    static DataTypeRegistry s_instance;
    return s_instance;
}

bool DataTypeRegistry::registerType(const NodeDataType& type,
                                    std::function<std::shared_ptr<NodeData>()> factory)
{
    if (type.id.isEmpty()) {
        qWarning() << "DataTypeRegistry::registerType - Attempted to register an empty type ID.";
        return false;
    }

    // Check if the ID already exists
    if (_registeredTypes.count(type.id)) {
        qWarning() << "DataTypeRegistry::registerType - Type ID" << type.id << "already registered.";
        // Optional: Allow overwriting? Depends on design.
        // _registeredTypes[type.id] = type;
        // if(factory) _typeFactories[type.id] = std::move(factory);
        // return true;
        return false; // No overwriting
    }

    // Add the type and optionally the factory
    _registeredTypes[type.id] = type;
    if (factory) {
        _typeFactories[type.id] = std::move(factory);
    }

    // qDebug() << "DataTypeRegistry: Registered type" << type.id << "(" << type.name << ")";
    return true;
}

bool DataTypeRegistry::typeExists(const QString& id) const
{
    return _registeredTypes.count(id) > 0;
}

NodeDataType DataTypeRegistry::getType(const QString& id) const
{
    auto it = _registeredTypes.find(id);
    if (it != _registeredTypes.end()) {
        return it->second; // Return the found NodeDataType
    }
    // Not found, return the invalid type
    qWarning() << "DataTypeRegistry::getType - Type ID" << id << "not found.";
    return _invalidType;
}

std::optional<NodeDataType> DataTypeRegistry::getTypeOpt(const QString& id) const
{
     auto it = _registeredTypes.find(id);
    if (it != _registeredTypes.end()) {
        return it->second; // Return std::optional containing the value
    }
    return std::nullopt; // Return empty std::optional
}

QList<NodeDataType> DataTypeRegistry::getAvailableTypes() const
{
    QList<NodeDataType> types;
    types.reserve(_registeredTypes.size()); // Reserve memory for efficiency

    // Iterate over the map and add the values to the list
    for (const auto& pair : _registeredTypes) {
        types.append(pair.second);
    }

    // Optional: Sort the list by name or ID before returning
    std::sort(types.begin(), types.end(), [](const NodeDataType& a, const NodeDataType& b) {
        return a.name < b.name; // Sort by name
    });

    return types;
}

std::shared_ptr<NodeData> DataTypeRegistry::createDataInstance(const QString& id) const
{
    auto factory_it = _typeFactories.find(id);
    if (factory_it != _typeFactories.end()) {
        // Factory found, call it to create an instance
        const auto& factory = factory_it->second;
        if (factory) { // Ensure the factory is not null
            return factory();
        } else {
             qWarning() << "DataTypeRegistry::createDataInstance - Null factory registered for type ID" << id;
        }
    } else {
         qWarning() << "DataTypeRegistry::createDataInstance - No factory registered for type ID" << id;
    }

    // No factory found or factory was null
    return nullptr;
}
