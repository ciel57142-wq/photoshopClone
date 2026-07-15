#pragma once
#include "ai/AIProvider.h"
#include <QString>

// Stub for HTTP inference endpoints.
class RemoteProvider : public AIProvider {
public:
    explicit RemoteProvider(QString endpoint = {})
        : m_endpoint(std::move(endpoint)) {}

    QString name() const override { return "Remote"; }
    QList<ModelInfo> availableModels() const override;
    QFuture<AIResult> run(const AITask& task,
                          const QString& modelId) override;

private:
    QString m_endpoint;
};
