#pragma once

#include "GlobalNodeModelRegistry.hpp"
#include <QtCore/QDebug>

/**
 * @brief (C++17+) Registers a default-constructible node model. Usable in header files.
 *
 * This macro uses an inline static variable for registration, allowing it to be
 * placed in header files without ODR violations (requires C++17).
 * The constructor of this inline static variable performs the registration
 * when the program starts.
 *
 * @param CLASS_NAME The class name of the node model.
 * @param CATEGORY_NAME_STRING The string name of the category for the node.
 */
#define REGISTER_NODE_MODEL(CLASS_NAME, CATEGORY_NAME_STRING) \
    [[maybe_unused]] struct NodeModel_##CLASS_NAME { \
        NodeModel_##CLASS_NAME() { \
            qDebug() << "Registering model:" << #CLASS_NAME; \
            GlobalNodeModelRegistry::instance()->registerModel<CLASS_NAME>(CATEGORY_NAME_STRING); \
        } \
    } inline g_registrar_instance_##CLASS_NAME;

/**
 * @brief (C++17+) Registers a node model using a factory. Usable in header files.
 *
 * Similar to REGISTER_NODE_MODEL, but for factory-based registration.
 * Requires C++17. The constructor of the inline static variable performs
 * the registration when the program starts.
 *
 * @param CLASS_NAME The class name of the node model.
 * @param CATEGORY_NAME_STRING The string name of the category for the node.
 * @param FACTORY_FUNCTION A callable object (e.g., lambda) returning std::unique_ptr<CLASS_NAME>.
 */
#define REGISTER_NODE_MODEL_WITH_FACTORY(CLASS_NAME, CATEGORY_NAME_STRING, FACTORY_FUNCTION) \
    [[maybe_unused]] struct NodeModelFactory_##CLASS_NAME { \
        NodeModelFactory_##CLASS_NAME() { \
            GlobalNodeModelRegistry::instance()->registerModel<CLASS_NAME>(FACTORY_FUNCTION, CATEGORY_NAME_STRING); \
        } \
    } inline g_factory_registrar_instance_##CLASS_NAME;

/**
 * @brief Defines the static Name() method and overrides the instance name() method.
 *
 * This macro should be used within the public section of a class definition that
 * inherits from a base class declaring 'virtual QString name() const'.
 *
 * @param ModelNameString The string literal for the node's name.
 */
#define NODE_MODEL_NAME(ModelNameString) \
public: \
    /* Defines the static method to get the model's name. */ \
    /* This can be used by the registry without instantiating the model. */ \
    static ::QString Name() { return QStringLiteral(ModelNameString); } \
    /* Overrides the virtual instance method from a base class to return the model's name. */ \
    /* The 'override' keyword ensures a virtual method in a base class is being overridden. */ \
    ::QString name() const override { return QStringLiteral(ModelNameString); }
