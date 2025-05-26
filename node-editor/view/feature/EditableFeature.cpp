#include "EditableFeature.h"
#include "view/dialog/NodePortEditorDialog.h"
#include "view/node/DynamicPortsNodeModel.h"

#include <QDebug>
#include <QWidget>

EditableFeature::EditableFeature(DynamicPortsNodeModel* model)
    : NodeStateAccessorFeature(model)
{
    // _model is initialized in NodeStateAccessorFeature's constructor
    Q_ASSERT(_model != nullptr && "Model pointer cannot be null for NodeStateAccessorFeature base.");
    Q_ASSERT(static_cast<DynamicPortsNodeModel*>(_model) != nullptr && "Model must be a DynamicPortsNodeModel.");
}

/**
 * @brief Opens the NodePortEditorDialog, passing itself (the feature) as context.
 * @param parent Optional parent widget for the dialog.
 */
void EditableFeature::showPortEditorDialog(QWidget* parent)
{
    qDebug() << _model->caption() << "double-clicked. Showing ports dialog via NodePortEditorDialog.";
    // Pass 'this' (the EditableFeature instance) to the dialog.
    // The dialog will then use getDynamicPortsNodeModel() and getRegistry() from this feature.
    NodePortEditorDialog editorDialog(this, parent);
    editorDialog.exec(); // Show the dialog modally
}

/**
 * @brief Retrieves either input or output port definitions based on portType.
 * This leverages the getInputPorts() and getOutputPorts() methods from the
 * NodeStateAccessorFeature base class.
 * @param portType The type of port (In or Out).
 * @return A const reference to the vector of PortInfo.
 */
const std::vector<PortInfo>& EditableFeature::getPorts(QtNodes::PortType portType) const
{
    // getInputPorts() and getOutputPorts() are inherited from NodeStateAccessorFeature
    // and access _model->_inputPorts and _model->_outputPorts respectively.
    return (portType == QtNodes::PortType::In) ? getInputPorts() : getOutputPorts();
}

/**
 * @brief Returns a pointer to the DynamicPortsNodeModel.
 * This is obtained by casting the _model pointer (which is BaseNodeDelegateModel*)
 * stored in the NodeStateAccessorFeature base class.
 * @return Pointer to the DynamicPortsNodeModel.
 */
DynamicPortsNodeModel* EditableFeature::getDynamicPortsNodeModel() const
{
    // _model is a protected member of NodeStateAccessorFeature (BaseNodeDelegateModel*)
    return static_cast<DynamicPortsNodeModel*>(_model);
}
