#pragma once

#include <vector>
#include <memory>
#include "view/node/BaseNodeDelegateModel.h"

/**
 * @brief A utility class for accessing and modifying the protected state
 * of a BaseNodeDelegateModel.
 *
 * This class is designed to be held as a member variable by other classes
 * (e.g., features, dialogs) that need to interact with a BaseNodeDelegateModel's
 * internal state without directly inheriting from it. It encapsulates the necessary
 * pointers and provides a public interface for controlled access to protected members
 * and a few protected functions. BaseNodeDelegateModel declares this class as a friend,
 * allowing it to bypass C++ access specifiers.
 */
class NodeStateAccessor
{
public:
    explicit NodeStateAccessor(BaseNodeDelegateModel* model)
        : _model(model)
    {
        Q_ASSERT(_model != nullptr && "NodeStateAccessor must be initialized with a valid model pointer.");
    }

    virtual ~NodeStateAccessor() = default;

    // --- Getters for BaseNodeDelegateModel's protected members ---

    const std::vector<PortInfo>& getInputPorts() const {
        return _model->_inputPorts;
    }

    const std::vector<PortInfo>& getOutputPorts() const {
        return _model->_outputPorts;
    }

    const std::vector<std::shared_ptr<QtNodes::NodeData>>& getInputData() const {
        return _model->_inputData;
    }

    const std::vector<std::shared_ptr<QtNodes::NodeData>>& getOutputData() const {
        return _model->_outputData;
    }

	const QString& getCaption() const {
	    return _model->_nodeCaption;
    }

    // --- Getters for BaseNodeDelegateModel's protected members (non-const access) ---
    // WARNING: Modifying these directly can have side effects.
    // Ensure consistency, e.g., by calling initializeDataVectors() if port counts change.

    std::vector<PortInfo>& getInputPorts() {
        return _model->_inputPorts;
    }

    std::vector<PortInfo>& getOutputPorts() {
        return _model->_outputPorts;
    }

    // --- Indirect callers for BaseNodeDelegateModel's protected functions ---

    /**
     * @brief Indirectly calls BaseNodeDelegateModel::processInputs().
     * This triggers the core logic of the node.
     * Note: processInputs() is pure virtual in BaseNodeDelegateModel and
     * must be implemented by the concrete derived node class.
     */
    void callProcessInputs() {
        _model->processInputs(); // This will call the derived class's implementation
    }

	void setCaption(const QString& caption) {
	    _model->setNodeCaption(caption);
    }

    // Getter for the model
    BaseNodeDelegateModel* getModel() const { return _model; }

	void setModel(BaseNodeDelegateModel* model) { _model = model; }

protected:
    BaseNodeDelegateModel* _model; // Non-owning pointer
};