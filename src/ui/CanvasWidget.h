#pragma once
#include <QWidget>
#include <QColor>
#include <QRect>
#include "core/Document.h"

class CanvasWidget : public QWidget {
    Q_OBJECT
public:
    enum Tool { Brush, Select };

    explicit CanvasWidget(Document* doc, QWidget* parent = nullptr);
    void refresh();
    void clearSelection();

    void setTool(Tool t) { m_tool = t; }
    void setBrushColor(const QColor& c) { m_brushColor = c; }
    void setBrushSize(int s) { m_brushSize = s; }

    // Selection in document coordinates (empty = whole document).
    QRect selectionRect() const;
    bool hasSelection() const { return m_hasSelection; }

signals:
    void documentChanged();

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;

private:
    QPoint docTopLeft() const;
    QPoint toDoc(const QPoint& widgetPt) const;
    void paintAt(const QPoint& docPt);

    Document* m_doc;
    Tool      m_tool = Brush;
    QColor    m_brushColor = Qt::black;
    int       m_brushSize = 12;

    bool   m_drawing = false;
    QPoint m_lastDocPt;

    bool   m_hasSelection = false;
    bool   m_selecting = false;
    QPoint m_selStartDoc;
    QRect  m_selRectDoc;
};
