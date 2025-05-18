#include "EditableNodeModel.h"
#include "DataTypeRegistry.hpp"
#include <QDebug>

/**
 * @brief Constructs an EditableNodeModel.
 * @param registry The DataTypeRegistry used for defining port data types.
 * This registry is passed to both the DynamicPortsNodeModel base (for port management)
 * and the EditableFeature base (for the port editor dialog).
 */
EditableNodeModel::EditableNodeModel(std::shared_ptr<DataTypeRegistry> registry)
    : DynamicPortsNodeModel(registry),
      EditableFeature(this, registry)
{
}

QString EditableNodeModel::caption() const
{
    return QStringLiteral("Editable Node");
}

QString EditableNodeModel::name() const
{
    // This name should be unique for registering the model with a factory
    return QStringLiteral("EditableNodeModel");
}

void EditableNodeModel::processInputs()
{
}

/**
 * @brief Called when the node's graphical representation is double-clicked.
 * This implementation delegates to the EditableFeature to show the port editor dialog.
 */
void EditableNodeModel::onNodeDoubleClicked()
{
    qDebug() << caption() << "double-clicked. Delegating to EditableFeature.";
    // Call the method from EditableFeature.
    // 'this' is an EditableNodeModel, which IS AN EditableFeature.
    // The optional parent widget can be passed if available, e.g., from the view.
    EditableFeature::showPortEditorDialog(); // or just showPortEditorDialog();
}
