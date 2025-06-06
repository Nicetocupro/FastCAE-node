#include "EditableFeature.h"
#include "view/dialog/NodePortEditorDialog.h"
#include "viewmodel/node/DynamicPortsNodeModel.h"

#include <QDebug>
#include <QWidget>

EditableFeature::EditableFeature(DynamicPortsNodeModel* model)
	: _model(model)
{
	Q_ASSERT(_model != nullptr && "Model pointer cannot be null for EditableFeature.");
}

/**
 * @brief Opens the NodePortEditorDialog, passing the underlying model.
 * @param parent Optional parent widget for the dialog.
 */
void EditableFeature::showPortEditorDialog(QWidget* parent)
{
	Q_ASSERT(_model); // Ensure model is valid
	qDebug() << _model->caption() << "double-clicked. Showing ports dialog via NodePortEditorDialog.";
	// Pass the model directly to the dialog.
	NodePortEditorDialog editorDialog(_model, parent);
	editorDialog.exec(); // Show the dialog modally
}

