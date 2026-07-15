#include "ui/MainWindow.h"
#include "ui/CanvasWidget.h"
#include "ui/LayerPanel.h"
#include "ui/AIPanel.h"
#include "ai/LocalProvider.h"
#include "ai/RemoteProvider.h"

#include <QDockWidget>
#include <QToolBar>
#include <QAction>
#include <QActionGroup>
#include <QSpinBox>
#include <QLabel>
#include <QColorDialog>
#include <QFileDialog>
#include <QMenuBar>
#include <QMessageBox>

MainWindow::MainWindow() {
    m_doc = std::make_unique<Document>(QSize(800, 600));

    m_registry = std::make_unique<ModelRegistry>();
    m_registry->addProvider(std::make_unique<LocalProvider>());
    m_registry->addProvider(std::make_unique<RemoteProvider>());

    m_canvas = new CanvasWidget(m_doc.get(), this);
    setCentralWidget(m_canvas);

    // Layers dock
    auto* layerDock = new QDockWidget("Layers", this);
    m_layerPanel = new LayerPanel(m_doc.get(), this);
    layerDock->setWidget(m_layerPanel);
    addDockWidget(Qt::RightDockWidgetArea, layerDock);
    connect(m_layerPanel, &LayerPanel::changed, m_canvas, &CanvasWidget::refresh);

    // AI dock
    auto* aiDock = new QDockWidget("AI", this);
    auto* aiPanel = new AIPanel(m_registry.get(), m_doc.get(), m_canvas, this);
    aiDock->setWidget(aiPanel);
    addDockWidget(Qt::RightDockWidgetArea, aiDock);
    connect(aiPanel, &AIPanel::documentChanged, this, [this]{
        m_layerPanel->rebuild();
        m_canvas->refresh();
    });

    buildToolBar();

    // File menu
    auto* fileMenu = menuBar()->addMenu("&File");
    auto* openAct = fileMenu->addAction("&Open...");
    auto* saveAct = fileMenu->addAction("&Save As...");
    connect(openAct, &QAction::triggered, this, &MainWindow::openImage);
    connect(saveAct, &QAction::triggered, this, &MainWindow::saveImage);

    setWindowTitle("PhotoClone");
    resize(1200, 760);
}

void MainWindow::buildToolBar() {
    auto* tb = addToolBar("Tools");

    auto* group = new QActionGroup(this);
    auto* brushAct = tb->addAction("Brush");
    auto* selAct   = tb->addAction("Select");
    brushAct->setCheckable(true);
    selAct->setCheckable(true);
    brushAct->setChecked(true);
    group->addAction(brushAct);
    group->addAction(selAct);

    connect(brushAct, &QAction::triggered, this,
            [this]{ m_canvas->setTool(CanvasWidget::Brush); });
    connect(selAct, &QAction::triggered, this,
            [this]{ m_canvas->setTool(CanvasWidget::Select); });

    tb->addSeparator();
    tb->addWidget(new QLabel(" Size "));
    auto* sizeBox = new QSpinBox(this);
    sizeBox->setRange(1, 200);
    sizeBox->setValue(12);
    tb->addWidget(sizeBox);
    connect(sizeBox, qOverload<int>(&QSpinBox::valueChanged), this,
            [this](int v){ m_canvas->setBrushSize(v); });

    auto* colorAct = tb->addAction("Color");
    connect(colorAct, &QAction::triggered, this, [this]{
        const QColor c = QColorDialog::getColor(Qt::black, this, "Brush color");
        if (c.isValid()) m_canvas->setBrushColor(c);
    });
}

void MainWindow::openImage() {
    const QString path = QFileDialog::getOpenFileName(
        this, "Open image", {}, "Images (*.png *.jpg *.jpeg *.bmp)");
    if (path.isEmpty()) return;
    QImage img(path);
    if (img.isNull()) {
        QMessageBox::warning(this, "Open", "Could not load image.");
        return;
    }
    m_doc->resetWithImage(img);
    m_canvas->clearSelection();
    m_layerPanel->rebuild();
    m_canvas->refresh();
}

void MainWindow::saveImage() {
    const QString path = QFileDialog::getSaveFileName(
        this, "Save image", "output.png", "PNG (*.png)");
    if (path.isEmpty()) return;
    m_doc->composite().save(path);
}
