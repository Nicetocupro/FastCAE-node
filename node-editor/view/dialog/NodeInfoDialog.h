#pragma once

#include <QtNodes/NodeData>
#include <QDialog>
#include <memory>
#include <QString>

#include "view/feature/NodeStateAccessor.hpp"

// Forward declarations
class QTableWidget;
class QTableWidgetItem;
class QPushButton;
class QLineEdit;

/**
 * @brief Dialog to display node information (ports, types, values) and set unconnected inputs.
 */
class NodeInfoDialog : public QDialog
{
	Q_OBJECT

public:
	/**
	 * @brief Constructor for NodeInfoDialog.
	 * @param model Pointer to the BaseNodeDelegateModel.
	 * @param parent Optional parent widget.
	 */
	explicit NodeInfoDialog(BaseNodeDelegateModel* model, QWidget *parent = nullptr);

private slots:
	// Slot called when a "Set Value" button in the input table is clicked.
	void onSetInputValueClicked();
	void onCaptionEdited(const QString& newCaption);

private:
	// Helper function to populate the input and output tables.
	void populateTables();

	// Helper function to create and configure the table widgets.
	void setupTables();

	// Helper to format the value string for display (handles long strings).
	void displayValueInCell(QTableWidget* table, int row, int col, const std::shared_ptr<QtNodes::NodeData>& data);

	NodeStateAccessor _stateAccessor; // Holds an instance of NodeStateAccessor

	QLineEdit* _captionEdit;
	QTableWidget* _inputTable;
	QTableWidget* _outputTable;
	QPushButton* _closeButton;
};