#include "InspectableFeature.h"

#include "view/dialog/NodeInfoDialog.h"
#include <QDebug>

InspectableFeature::InspectableFeature(BaseNodeDelegateModel* model)
	: _model(model)
{
	Q_ASSERT(_model != nullptr);
}

void InspectableFeature::showNodeInfoDialog(QWidget* parent)
{
	Q_ASSERT(_model); // Ensure model is valid
	qDebug() << _model->caption() << "double-clicked. Showing info dialog via InspectableFeature.";

	// Create and show the dialog, passing the model
	NodeInfoDialog dialog(_model, parent); // Pass the model
	dialog.exec(); // Show modally
}
