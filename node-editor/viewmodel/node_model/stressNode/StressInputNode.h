#pragma once

#include "viewmodel/node/BaseNodeDelegateModel.h"
#include "view/feature/NodeDropTargetFeature.h"
#include "model/VectorStringData.hpp"
#include "view/utils/FileSystemUtils.h"

#include <QFileInfo>
#include <QMimeData>
#include <QUrl>
#include <algorithm> // For std::all_of

/**
 * @brief Node for inputting stress data file paths via drag-and-drop.
 * This node accepts .lis files or folders containing them, and outputs
 * the paths as VectorStringData.
 */
class StressInputNode : public BaseNodeDelegateModel, public NodeDropTargetFeature
{
	NODE_MODEL_NAME("Stress Data Input")

public:
	StressInputNode();
	~StressInputNode() override = default;

	// Overridden from BaseNodeDelegateModel
	void processInputs() override;
	QWidget* embeddedWidget() override;	// Returns the drop widget for UI

	// Overridden from NodeDropTargetFeature
	bool canAcceptDrag(const QMimeData* mimeData) const override;
	bool handleDrop(const QMimeData* mimeData) override;

protected:
	// Override shouldSavePortData if you want to explicitly save the output of this node
	// For this node, it's generally not needed as its output is typically just passed on.
	bool shouldSavePortData(PortType portType, PortIndex portIndex) const override
	{
		if (portType == PortType::Out)
			return true;
		return BaseNodeDelegateModel::shouldSavePortData(portType, portIndex);
	}
};
REGISTER_NODE_MODEL(StressInputNode, "stress")
