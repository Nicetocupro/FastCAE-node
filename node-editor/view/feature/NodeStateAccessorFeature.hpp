#pragma once

#include <vector>
#include <memory>
#include "view/node/BaseNodeDelegateModel.h"

/**
 * @brief A base class for features that need to interact with the protected state
 * of a BaseNodeDelegateModel.
 *
 * This class holds a pointer to a BaseNodeDelegateModel instance and provides
 * public getters and setters for its protected members, as well as wrappers
 * for its protected functions. BaseNodeDelegateModel declares this class as a friend.
 */
class NodeStateAccessorFeature
{
public:
    explicit NodeStateAccessorFeature(BaseNodeDelegateModel* model)
        : _model(model)
    {
        Q_ASSERT(_model != nullptr && "NodeStateAccessorFeature must be initialized with a valid model pointer.");
    }

    virtual ~NodeStateAccessorFeature() = default;

    // --- Getters for BaseNodeDelegateModel's protected members ---

    const std::vector<PortInfo>& getInputPorts() const {
        Q_ASSERT(_model);
        return _model->_inputPorts;
    }

    const std::vector<PortInfo>& getOutputPorts() const {
        Q_ASSERT(_model);
        return _model->_outputPorts;
    }

    const std::vector<std::shared_ptr<QtNodes::NodeData>>& getInputData() const {
        Q_ASSERT(_model);
        return _model->_inputData;
    }

    const std::vector<std::shared_ptr<QtNodes::NodeData>>& getOutputData() const {
        Q_ASSERT(_model);
        return _model->_outputData;
    }

    // --- Getters for BaseNodeDelegateModel's protected members (non-const access) ---
    // WARNING: Modifying these directly can have side effects.
    // Ensure consistency, e.g., by calling initializeDataVectors() if port counts change.

    std::vector<PortInfo>& getInputPorts() {
        Q_ASSERT(_model);
        return _model->_inputPorts;
    }

    std::vector<PortInfo>& getOutputPorts() {
        Q_ASSERT(_model);
        return _model->_outputPorts;
    }

    std::vector<std::shared_ptr<QtNodes::NodeData>>& getInputData() {
        Q_ASSERT(_model);
        return _model->_inputData;
    }

    std::vector<std::shared_ptr<QtNodes::NodeData>>& getOutputData() {
        Q_ASSERT(_model);
        return _model->_outputData;
    }

    // --- Indirect callers for BaseNodeDelegateModel's protected functions ---

    /**
     * @brief Indirectly calls BaseNodeDelegateModel::processInputs().
     * This triggers the core logic of the node.
     * Note: processInputs() is pure virtual in BaseNodeDelegateModel and
     * must be implemented by the concrete derived node class.
     */
    void callProcessInputs() {
        Q_ASSERT(_model);
        _model->processInputs(); // This will call the derived class's implementation
    }

    // Getter for the model, useful for NodeInfoDialog
    BaseNodeDelegateModel* getModel() const { return _model; }

protected:
    BaseNodeDelegateModel* _model; // Non-owning pointer
};