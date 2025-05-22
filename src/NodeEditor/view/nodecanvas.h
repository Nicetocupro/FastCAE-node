#pragma once

#include <QtNodes/GraphicsView>

#include "canvasmodel.h"

using QtNodes::GraphicsView;

class NODE_EDITOR_PUBLIC NodeCanvas : public GraphicsView {
    Q_OBJECT

public:
    explicit NodeCanvas(CanvasModel* model, QWidget* parent = nullptr);
    ~NodeCanvas() = default;

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dropEvent(QDropEvent* event) override;

    //void contextMenuEvent(QContextMenuEvent* event) override;
private:
    CanvasModel* m_model;
};