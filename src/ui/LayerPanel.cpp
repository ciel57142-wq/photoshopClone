#include "ui/LayerPanel.h"
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

LayerPanel::LayerPanel(Document* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Layers"));

    m_list = new QListWidget(this);
    layout->addWidget(m_list);

    auto* row = new QHBoxLayout();
    auto* addBtn = new QPushButton("+ Layer", this);
    row->addWidget(addBtn);
    layout->addLayout(row);

    connect(addBtn, &QPushButton::clicked, this, [this]() {
        m_doc->addLayer(QString("Layer %1").arg(m_doc->layerCount()));
        rebuild();
        emit changed();
    });

    connect(m_list, &QListWidget::currentRowChanged, this, [this](int row) {
        if (row < 0) return;
        // List is top-to-bottom = topmost layer first.
        const int idx = m_doc->layerCount() - 1 - row;
        m_doc->setActiveIndex(idx);
    });

    rebuild();
}

void LayerPanel::rebuild() {
    m_list->blockSignals(true);
    m_list->clear();
    for (int i = m_doc->layerCount() - 1; i >= 0; --i)
        m_list->addItem(m_doc->layerAt(i)->name());
    // Reflect active layer selection.
    const int row = m_doc->layerCount() - 1 - m_doc->activeIndex();
    if (row >= 0 && row < m_list->count())
        m_list->setCurrentRow(row);
    m_list->blockSignals(false);
}
