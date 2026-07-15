#include "ui/AIPanel.h"
#include "ui/CanvasWidget.h"
#include "core/Document.h"
#include <QComboBox>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFutureWatcher>
#include <QPainter>

AIPanel::AIPanel(ModelRegistry* registry, Document* doc,
                 CanvasWidget* canvas, QWidget* parent)
    : QWidget(parent), m_registry(registry), m_doc(doc), m_canvas(canvas) {
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("AI Assist"));

    layout->addWidget(new QLabel("Model:"));
    m_modelBox = new QComboBox(this);
    for (const auto& m : m_registry->allModels())
        m_modelBox->addItem(m.displayName + "  [" + m.providerName + "]",
                            m.id);
    layout->addWidget(m_modelBox);

    auto* segBtn = new QPushButton("Segment selection", this);
    auto* inpBtn = new QPushButton("Inpaint", this);
    auto* upBtn  = new QPushButton("Upscale", this);
    layout->addWidget(segBtn);
    layout->addWidget(inpBtn);
    layout->addWidget(upBtn);

    m_status = new QLabel("Ready.", this);
    m_status->setWordWrap(true);
    layout->addWidget(m_status);
    layout->addStretch();

    connect(segBtn, &QPushButton::clicked, this, [this]{ runTask(AITask::Segment); });
    connect(inpBtn, &QPushButton::clicked, this, [this]{ runTask(AITask::Inpaint); });
    connect(upBtn,  &QPushButton::clicked, this, [this]{ runTask(AITask::Upscale); });
}

void AIPanel::runTask(AITask::Type type) {
    const QString modelId = m_modelBox->currentData().toString();
    AIProvider* provider = m_registry->providerFor(modelId);
    if (!provider) { m_status->setText("No provider for model."); return; }

    const QRect sel = m_canvas->selectionRect();
    Layer* src = m_doc->activeLayer();
    if (!src) { m_status->setText("No active layer."); return; }
    if (sel.width() < 1 || sel.height() < 1) {
        m_status->setText("Selection too small.");
        return;
    }

    AITask task;
    task.type = type;
    task.region = src->image().copy(sel);

    m_status->setText("Running " + modelId + " ...");

    auto* watcher = new QFutureWatcher<AIResult>(this);
    connect(watcher, &QFutureWatcher<AIResult>::finished, this,
            [this, watcher, sel]() {
        const AIResult res = watcher->result();
        watcher->deleteLater();
        if (!res.ok) { m_status->setText("Failed: " + res.error); return; }

        // Non-destructive: place result on a new layer at the selection.
        Layer* out = m_doc->addLayer("AI Result");
        QPainter p(&out->image());
        p.drawImage(sel.topLeft(), res.image);
        p.end();

        m_status->setText("Done. Result on new layer.");
        m_canvas->refresh();
        emit documentChanged();
    });

    watcher->setFuture(provider->run(task, modelId));
}
