#pragma once

#include <QtCore/QObject>
#include <QtGui/QPixmap> // Include QPixmap header
#include <QtWidgets/QLabel>

#include <QtNodes/NodeDelegateModel>
#include <QtNodes/NodeDelegateModelRegistry> // Include if you plan to register it

// Forward declaration is sufficient here if PixmapData isn't used
// #include "PixmapData.hpp" 

using QtNodes::NodeData;
using QtNodes::NodeDataType;
using QtNodes::NodeDelegateModel;
using QtNodes::PortIndex;
using QtNodes::PortType;

/**
 * @brief A NodeDelegateModel that displays a static, predefined image.
 *
 * This model loads an image specified during construction and displays
 * it in an embedded QLabel. It has no input or output ports and does
 * not transfer image data.
 */
class StaticImageDisplayModel : public NodeDelegateModel
{
    Q_OBJECT // Good practice, even if no signals/slots are used initially

public:
    /**
     * @brief Constructs the model and loads the image.
     * @param imagePath The file path to the image to be displayed.
     */
    StaticImageDisplayModel(const QString &imagePath = QString()); // Provide default constructor

    ~StaticImageDisplayModel() = default;

public:
    //--- Node Metadata ---

    QString caption() const override { return QString("Static Image"); }

    QString name() const override { return QString("StaticImageDisplayModel"); }

    // Optional: provide a more specific model name if needed
    // virtual QString modelName() const override { return QString("Static Image Display"); }

    //--- Port Information (No Ports) ---

    unsigned int nPorts(PortType const portType) const override;

    // Not strictly needed as nPorts returns 0, but good practice to override
    NodeDataType dataType(PortType const portType, PortIndex const portIndex) const override;

    //--- Data Handling (No Data Transfer) ---

    // No output data
    std::shared_ptr<NodeData> outData(PortIndex const port) override;

    // No input data processing needed
    void setInData(std::shared_ptr<NodeData>, PortIndex const portIndex) override {}

    //--- Widget Display ---

    QWidget *embeddedWidget() override { return _label; }

    // Allow resizing the node, which will rescale the image
    bool resizable() const override { return true; }

protected:
    // Handle resize events for the label to rescale the pixmap
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    QLabel *_label;   // The widget displaying the image
    QPixmap _pixmap;  // The loaded static image data
};
