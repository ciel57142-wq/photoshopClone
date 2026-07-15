#pragma once
#include "ai/AITask.h"
#include <QFuture>
#include <QList>
#include <QString>

// Both local and remote providers implement this.
class AIProvider {
public:
    virtual ~AIProvider() = default;
    virtual QString name() const = 0;
    virtual QList<ModelInfo> availableModels() const = 0;
    virtual QFuture<AIResult> run(const AITask& task,
                                  const QString& modelId) = 0;
};
