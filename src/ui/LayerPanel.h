#pragma once
#include <QWidget>
#include "core/Document.h"

class QListWidget;

class LayerPanel : public QWidget {
    Q_OBJECT
public:
    explicit LayerPanel(Document* doc, QWidget* parent = nullptr);
    void rebuild();

signals:
    void changed();

private:
    Document*    m_doc;
    QListWidget* m_list;
};
