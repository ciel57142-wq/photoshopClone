#include "ai/ModelRegistry.h"

void ModelRegistry::addProvider(std::unique_ptr<AIProvider> p) {
    m_providers.push_back(std::move(p));
}

QList<ModelInfo> ModelRegistry::allModels() const {
    QList<ModelInfo> out;
    for (const auto& p : m_providers)
        out.append(p->availableModels());
    return out;
}

AIProvider* ModelRegistry::providerFor(const QString& modelId) const {
    for (const auto& p : m_providers)
        for (const auto& m : p->availableModels())
            if (m.id == modelId) return p.get();
    return nullptr;
}
