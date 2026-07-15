#pragma once
#include <QMainWindow>
#include <memory>
#include "core/Document.h"
#include "ai/ModelRegistry.h"

class CanvasWidget;
class LayerPanel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow();

private:
    void buildToolBar();
    void openImage();
    void saveImage();

    std::unique_ptr<Document>      m_doc;
    std::unique_ptr<ModelRegistry> m_registry;
    CanvasWidget*                  m_canvas = nullptr;
    LayerPanel*                    m_layerPanel = nullptr;
};
