#pragma once

#include <QWidget>

class BaseNodeDelegateModel;

class InspectableFeature
{
public:
	explicit InspectableFeature(BaseNodeDelegateModel* model);
	virtual ~InspectableFeature() = default;

protected:
	/**
	 * @brief Shows the NodeInfoDialog.
	 * @param parent Optional parent widget for the dialog.
	 */
	void showNodeInfoDialog(QWidget* parent = nullptr);

private:
	BaseNodeDelegateModel* _model;
};