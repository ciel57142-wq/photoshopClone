#pragma once
#include "ai/AIProvider.h"
#include <memory>
#include <vector>

// Aggregates all providers so the UI can list every model in one place.
class ModelRegistry {
public:
    void addProvider(std::unique_ptr<AIProvider> p);
    QList<ModelInfo> allModels() const;
    AIProvider* providerFor(const QString& modelId) const;

private:
    std::vector<std::unique_ptr<AIProvider>> m_providers;
};
