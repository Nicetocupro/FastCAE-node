#pragma once

#include <QtNodes/NodeDelegateModelRegistry>
#include <memory>

using QtNodes::NodeDelegateModelRegistry;

/**
 * @class GlobalNodeModelRegistry
 * @brief Provides global access to a singleton instance of QtNodes::NodeDelegateModelRegistry.
 *
 * This class uses the "Magic Static" (Meyers' Singleton) pattern to ensure that
 * a single shared instance of QtNodes::NodeDelegateModelRegistry is created and used
 * throughout the application. This instance can then be populated using registration macros.
 */
class GlobalNodeModelRegistry
{
public:
    /**
     * @brief Accesses the globally shared singleton instance of QtNodes::NodeDelegateModelRegistry.
     *
     * The instance is created on the first call to this function and is guaranteed
     * to be thread-safe for initialization from C++11 onwards.
     * @return A std::shared_ptr to the singleton QtNodes::NodeDelegateModelRegistry.
     */
    static std::shared_ptr<NodeDelegateModelRegistry> instance()
    {
        static auto registryInstance = std::make_shared<NodeDelegateModelRegistry>();

        return registryInstance;
    }
    
private:
    // Private constructor to prevent external instantiation.
    GlobalNodeModelRegistry() = delete;
    // Private destructor (not strictly necessary as it's uninstantiable, but good practice).
    ~GlobalNodeModelRegistry() = delete;

    // Delete copy and move constructors and assignment operators to enforce singleton property.
    GlobalNodeModelRegistry(const GlobalNodeModelRegistry&) = delete;
    GlobalNodeModelRegistry& operator=(const GlobalNodeModelRegistry&) = delete;
    GlobalNodeModelRegistry(GlobalNodeModelRegistry&&) = delete;
    GlobalNodeModelRegistry& operator=(GlobalNodeModelRegistry&&) = delete;

    // No static std::shared_ptr member needed here if using the "Magic Static"
    // pattern directly within the instance() method in the .cpp file.
};
