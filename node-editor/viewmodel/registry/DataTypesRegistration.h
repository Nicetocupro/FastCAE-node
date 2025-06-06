#pragma once

#include "viewmodel/registry/DataTypeRegistry.h"

/**
 * @brief (C++17+) Macro to register a NodeData type with the singleton DataTypeRegistry.
 * This macro can be used in header files (e.g., in the header defining the NodeData derived class).
 * It uses a C++17 inline variable to ensure the registration logic runs only once.
 * It assumes the ClassName has a static const member 'Type' (e.g., of type QtNodes::NodeDataType).
 */
#define REGISTER_NODEDATA_TYPE(ClassName) \
    /* Define the helper struct for NodeData type registration. */ \
    /* This struct is defined in the same scope as the macro invocation (e.g., global or a specific namespace). */ \
    /* Its name is made unique by appending the ClassName. */ \
    \
    /* C++17 inline variable declaration, using the compact form where the variable is defined with the struct. */ \
    /* This ensures that 'g_data_type_registrar_instance_##ClassName' has only one definition across all translation units, */ \
    /* even if this header is included multiple times. Its constructor is called once at program startup. */ \
    /* [[maybe_unused]] suppresses warnings if the instance variable 'g_data_type_registrar_instance_##ClassName' */ \
    /* itself isn't directly referenced elsewhere in the code. */ \
    [[maybe_unused]] struct NodeDataRegistrar_##ClassName { \
        /* The constructor of this helper struct performs the actual registration. */ \
        NodeDataRegistrar_##ClassName() { \
            /* Access the singleton DataTypeRegistry instance and register the type. */ \
            DataTypeRegistry::instance().registerType( \
                ClassName::Type, /* Use the static member 'Type' from the ClassName. */ \
                []() { /* Factory lambda: creates a std::shared_ptr to a new instance using the default constructor. */ \
                    return std::make_shared<ClassName>(); \
                } \
            ); \
        } \
    } inline g_data_type_registrar_instance_##ClassName;
