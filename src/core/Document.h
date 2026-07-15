#pragma once
#include "core/Layer.h"
#include <QImage>
#include <QSize>
#include <memory>
#include <vector>

class Document {
public:
    explicit Document(const QSize& size);

    // Replace all content with a single layer holding `img`.
    void resetWithImage(const QImage& img);

    QSize size() const { return m_size; }

    Layer* addLayer(const QString& name);
    Layer* layerAt(int i);
    int activeIndex() const { return m_active; }
    void setActiveIndex(int i) { m_active = i; }
    Layer* activeLayer() { return layerAt(m_active); }
    int layerCount() const { return int(m_layers.size()); }

    // Flatten all visible layers into one image for display.
    QImage composite() const;

private:
    QSize m_size;
    int   m_active = 0;
    std::vector<std::unique_ptr<Layer>> m_layers;
};
