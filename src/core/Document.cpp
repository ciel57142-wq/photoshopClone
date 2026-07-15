#include "core/Document.h"
#include <QPainter>

Document::Document(const QSize& size) : m_size(size) {
    addLayer("Background");
    layerAt(0)->image().fill(Qt::white);
}

void Document::resetWithImage(const QImage& img) {
    m_size = img.size();
    m_layers.clear();
    m_active = 0;
    Layer* bg = addLayer("Background");
    bg->image() = img.convertToFormat(QImage::Format_ARGB32_Premultiplied);
}

Layer* Document::addLayer(const QString& name) {
    m_layers.push_back(std::make_unique<Layer>(name, m_size));
    m_active = int(m_layers.size()) - 1;
    return m_layers.back().get();
}

Layer* Document::layerAt(int i) {
    if (i < 0 || i >= int(m_layers.size())) return nullptr;
    return m_layers[i].get();
}

QImage Document::composite() const {
    QImage out(m_size, QImage::Format_ARGB32_Premultiplied);
    out.fill(Qt::transparent);
    QPainter p(&out);
    for (const auto& layer : m_layers) {
        if (!layer->visible()) continue;
        p.setOpacity(layer->opacity());
        p.drawImage(0, 0, layer->image());
    }
    return out;
}
