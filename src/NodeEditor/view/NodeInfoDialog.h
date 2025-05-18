#pragma once

#include <QtNodes/NodeData>
#include <QDialog>
#include <memory>

#include "InspectableFeature.h"

// Forward declarations
// 前向声明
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
     * @param feature Pointer to the InspectableFeature that provides access to the node's data and the DataTypeRegistry. // 指向 InspectableFeature 的指针，该特性提供对节点数据和 DataTypeRegistry 的访问。
     * @param parent Optional parent widget. // 父窗口部件。
     */
    explicit NodeInfoDialog(InspectableFeature* feature, QWidget *parent = nullptr);

private slots:
    // Slot called when a "Set Value" button in the input table is clicked.
    // 输入表中“设置值”按钮被点击时调用的槽。
    void onSetInputValueClicked();

private:
    // Helper function to populate the input and output tables.
    // 用于填充输入和输出表格的辅助函数。
    void populateTables();

    // Helper function to create and configure the table widgets.
    // 用于创建和配置表格窗口部件的辅助函数。
    void setupTables();

    // Helper to format the value string for display (handles long strings).
    // 用于格式化要显示的值字符串（处理长字符串）的助手。
    void displayValueInCell(QTableWidget* table, int row, int col, const std::shared_ptr<QtNodes::NodeData>& data);

    InspectableFeature* _feature; // Pointer to the feature

    QTableWidget* _inputTable;
    QTableWidget* _outputTable;
    QPushButton* _closeButton;
};
