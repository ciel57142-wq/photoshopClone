#pragma once
#include "ai/AIProvider.h"

// Stub for offline inference (ONNX Runtime / GGML later).
class LocalProvider : public AIProvider {
public:
    QString name() const override { return "Local"; }
    QList<ModelInfo> availableModels() const override;
    QFuture<AIResult> run(const AITask& task,
                          const QString& modelId) override;
};
