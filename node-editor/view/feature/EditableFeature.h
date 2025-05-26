#pragma once

// Forward declarations
class DataTypeRegistry;
class NodePortEditorDialog;
class DynamicPortsNodeModel;
class BaseNodeDelegateModel;
class QWidget;

/**
 * @brief A feature that provides the capability to edit a node's dynamic ports
 * using a NodePortEditorDialog.
 *
 * This class is intended to be additionally inherited by a DynamicPortsNodeModel derivative.
 * The NodePortEditorDialog will interact with this feature to make changes to the node's ports.
 */
class EditableFeature
{
public:
	/**
	 * @brief Constructor for EditableFeature.
	 * @param model Pointer to the DynamicPortsNodeModel instance this feature will be associated with.
	 */
	explicit EditableFeature(DynamicPortsNodeModel* model);
	virtual ~EditableFeature() = default;

protected:
	/**
	 * @brief Opens the NodePortEditorDialog to allow editing of the node's ports.
	 * @param parent Optional parent widget for the dialog.
	 */
	void showPortEditorDialog(QWidget* parent = nullptr);

private:
	DynamicPortsNodeModel* _model;
};
