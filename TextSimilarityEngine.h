#pragma once
#ifndef TEXTSIMILARITYENGINE_H
#define TEXTSIMILARITYENGINE_H
#include "DetectionEngine.h"
#include <string>

struct ReferenceItem {
    string id;
    string content;
};

class TextSimilarityEngine : public DetectionEngine {
private:
    ReferenceItem referenceDatabase[50]; // Fixed array for references
    int referenceCount;
    int minTokenLength;

public:
    TextSimilarityEngine();
    AnalysisReport analyze(const Submission& sub) override;
    string getEngineType() const override;
    string serializeConfig() const override;
    void deserializeConfig(const string& data) override;

    void addReference(const string& id, const string& content);
    string serializeReferences() const; // Save references to string
    void loadReferences(const string& data); // Load references from string
};
#endif
