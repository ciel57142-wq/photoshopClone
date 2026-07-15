#include "ai/LocalProvider.h"
#include <QtConcurrent>

QList<ModelInfo> LocalProvider::availableModels() const {
    return {
        {"sam-local",        "SAM (segmentation)",    name()},
        {"realesrgan-local", "Real-ESRGAN (upscale)", name()},
    };
}

QFuture<AIResult> LocalProvider::run(const AITask& task,
                                     const QString& modelId) {
    // Runs off the UI thread. Replace body with real ONNX inference.
    // For now it applies a visible placeholder effect so the pipeline
    // is observable end-to-end: grayscale the region.
    return QtConcurrent::run([task, modelId]() -> AIResult {
        AIResult r;
        QImage img = task.region.convertToFormat(QImage::Format_ARGB32);
        for (int y = 0; y < img.height(); ++y) {
            auto* line = reinterpret_cast<QRgb*>(img.scanLine(y));
            for (int x = 0; x < img.width(); ++x) {
                const QRgb c = line[x];
                const int g = qGray(c);
                line[x] = qRgba(g, g, g, qAlpha(c));
            }
        }
        r.ok = true;
        r.image = img;
        return r;
    });
}
