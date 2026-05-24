#pragma once
#ifndef AIPATTERNENGINE_H
#define AIPATTERNENGINE_H
#include "DetectionEngine.h"
#include <string>

class AIPatternEngine : public DetectionEngine {
private:
    string aiMarkerKeywords[8];
    int keywordCount;

public:
    AIPatternEngine();
    AnalysisReport analyze(const Submission& sub) override;
    string getEngineType() const override;
    string serializeConfig() const override;
    void deserializeConfig(const string& data) override;

    bool containsUniformStructure(const string& text);
    double computePerplexity(const string& text);
};
#endif