#pragma once
#include <QImage>
#include <QString>

class Layer {
public:
    Layer(const QString& name, const QSize& size);

    QString name() const { return m_name; }
    void setName(const QString& n) { m_name = n; }

    bool visible() const { return m_visible; }
    void setVisible(bool v) { m_visible = v; }

    qreal opacity() const { return m_opacity; }
    void setOpacity(qreal o) { m_opacity = o; }

    QImage& image() { return m_image; }
    const QImage& image() const { return m_image; }

private:
    QString m_name;
    bool    m_visible = true;
    qreal   m_opacity = 1.0;
    QImage  m_image;   // ARGB32_Premultiplied
};
