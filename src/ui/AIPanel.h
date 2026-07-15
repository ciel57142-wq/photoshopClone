#pragma once
#include <QWidget>
#include "ai/ModelRegistry.h"
#include "ai/AITask.h"

class QComboBox;
class QLabel;
class CanvasWidget;
class Document;

class AIPanel : public QWidget {
    Q_OBJECT
public:
    AIPanel(ModelRegistry* registry, Document* doc,
            CanvasWidget* canvas, QWidget* parent = nullptr);

signals:
    void documentChanged();

private:
    void runTask(AITask::Type type);

    ModelRegistry* m_registry;
    Document*      m_doc;
    CanvasWidget*  m_canvas;
    QComboBox*     m_modelBox;
    QLabel*        m_status;
};
