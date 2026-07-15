#include "ai/RemoteProvider.h"
#include <QtConcurrent>

QList<ModelInfo> RemoteProvider::availableModels() const {
    return {
        {"remote-inpaint",  "Inpainting (API)", name()},
        {"remote-recolor",  "Recolor (API)",    name()},
    };
}

QFuture<AIResult> RemoteProvider::run(const AITask& task,
                                      const QString& modelId) {
    // Later: POST region+mask+params to m_endpoint via QNetworkAccessManager,
    // parse response, decode image. Placeholder effect for now: sepia tint,
    // so the remote path is visibly distinct from the local one.
    return QtConcurrent::run([task, modelId]() -> AIResult {
        AIResult r;
        QImage img = task.region.convertToFormat(QImage::Format_ARGB32);
        for (int y = 0; y < img.height(); ++y) {
            auto* line = reinterpret_cast<QRgb*>(img.scanLine(y));
            for (int x = 0; x < img.width(); ++x) {
                const QRgb c = line[x];
                const int rr = qRed(c), gg = qGreen(c), bb = qBlue(c);
                const int sr = qMin(255, int(0.393*rr + 0.769*gg + 0.189*bb));
                const int sg = qMin(255, int(0.349*rr + 0.686*gg + 0.168*bb));
                const int sb = qMin(255, int(0.272*rr + 0.534*gg + 0.131*bb));
                line[x] = qRgba(sr, sg, sb, qAlpha(c));
            }
        }
        r.ok = true;
        r.image = img;
        return r;
    });
}
