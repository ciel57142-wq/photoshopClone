#include "ui/CanvasWidget.h"
#include <QPainter>
#include <QMouseEvent>

CanvasWidget::CanvasWidget(Document* doc, QWidget* parent)
    : QWidget(parent), m_doc(doc) {
    setMinimumSize(m_doc->size());
    setMouseTracking(false);
}

void CanvasWidget::refresh() {
    setMinimumSize(m_doc->size());
    update();
}

void CanvasWidget::clearSelection() {
    m_hasSelection = false;
    update();
}

QPoint CanvasWidget::docTopLeft() const {
    const QSize s = m_doc->size();
    return QPoint((width() - s.width()) / 2, (height() - s.height()) / 2);
}

QPoint CanvasWidget::toDoc(const QPoint& widgetPt) const {
    return widgetPt - docTopLeft();
}

QRect CanvasWidget::selectionRect() const {
    if (!m_hasSelection)
        return QRect(QPoint(0, 0), m_doc->size());
    return m_selRectDoc.intersected(QRect(QPoint(0, 0), m_doc->size()));
}

void CanvasWidget::paintAt(const QPoint& docPt) {
    Layer* layer = m_doc->activeLayer();
    if (!layer) return;
    QPainter p(&layer->image());
    p.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(m_brushColor);
    pen.setWidth(m_brushSize);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    p.setPen(pen);
    if (m_lastDocPt.isNull() && !m_drawing)
        p.drawPoint(docPt);
    else
        p.drawLine(m_lastDocPt, docPt);
}

void CanvasWidget::mousePressEvent(QMouseEvent* e) {
    if (e->button() != Qt::LeftButton) return;
    const QPoint docPt = toDoc(e->pos());

    if (m_tool == Brush) {
        m_drawing = true;
        m_lastDocPt = docPt;
        paintAt(docPt);
        refresh();
        emit documentChanged();
    } else { // Select
        m_selecting = true;
        m_selStartDoc = docPt;
        m_selRectDoc = QRect(docPt, docPt);
        m_hasSelection = true;
        refresh();
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent* e) {
    const QPoint docPt = toDoc(e->pos());
    if (m_tool == Brush && m_drawing) {
        paintAt(docPt);
        m_lastDocPt = docPt;
        refresh();
        emit documentChanged();
    } else if (m_tool == Select && m_selecting) {
        m_selRectDoc = QRect(m_selStartDoc, docPt).normalized();
        refresh();
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent* e) {
    if (e->button() != Qt::LeftButton) return;
    m_drawing = false;
    m_selecting = false;
    m_lastDocPt = QPoint();
}

void CanvasWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.fillRect(rect(), QColor(40, 40, 40));

    const QPoint tl = docTopLeft();
    const QImage img = m_doc->composite();
    p.drawImage(tl, img);

    // Document border
    p.setPen(QColor(90, 90, 90));
    p.drawRect(QRect(tl, m_doc->size()));

    // Selection marquee
    if (m_hasSelection && m_selRectDoc.isValid()) {
        QPen dash(Qt::white);
        dash.setStyle(Qt::DashLine);
        p.setPen(dash);
        p.drawRect(m_selRectDoc.translated(tl));
    }
}
