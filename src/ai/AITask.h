#pragma once
#include <QImage>
#include <QVariantMap>

struct AITask {
    enum Type { Segment, Inpaint, Upscale, Denoise, Recolor };
    Type       type;
    QImage     region;   // selected pixels
    QImage     mask;     // optional
    QVariantMap params;  // prompt, strength, etc.
};

struct AIResult {
    bool    ok = false;
    QImage  image;       // result to place on a new layer
    QString error;
};

struct ModelInfo {
    QString id;
    QString displayName;
    QString providerName;
};
