#pragma once

#include <QtNodes/NodeData>
#include <QDialog>
#include <memory>

#include "InspectableFeature.h"

// Forward declarations
QT_BEGIN_NAMESPACE
class QTableWidget;
class QTableWidgetItem;
class QPushButton;
QT_END_NAMESPACE

/**
 * @brief Dialog to display node information (ports, types, values) and set unconnected inputs.
 * @brief 用于显示节点信息（端口、类型、值）并设置未连接输入的对话框。
 */
class NodeInfoDialog : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief Constructor for NodeInfoDialog.
     * @param feature Pointer to the InspectableFeature that provides access to the node's data and the DataTypeRegistry.
     * @param parent Optional parent widget.
     */
    explicit NodeInfoDialog(InspectableFeature* feature, QWidget *parent = nullptr);

private slots:
    // Slot called when a "Set Value" button in the input table is clicked.
    void onSetInputValueClicked();

private:
    // Helper function to populate the input and output tables.
    void populateTables();

    // Helper function to create and configure the table widgets.
    void setupTables();

    // Helper to format the value string for display (handles long strings).
    void displayValueInCell(QTableWidget* table, int row, int col, const std::shared_ptr<QtNodes::NodeData>& data);

    InspectableFeature* _feature; // Pointer to the feature

    QTableWidget* _inputTable;
    QTableWidget* _outputTable;
    QPushButton* _closeButton;
};
