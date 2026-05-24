#pragma once
#ifndef DETECTIONENGINE_H
#define DETECTIONENGINE_H
#include "Submission.h"
#include "AnalysisReport.h"
#include <string>

class DetectionEngine {
protected:
    string engineName;
    double confidenceThreshold;
    bool isEnabled;

public:
    DetectionEngine();
    virtual ~DetectionEngine();

    // Pure Virtual Functions for Polymorphism & File Handling
    virtual AnalysisReport analyze(const Submission& sub) = 0;
    virtual string getEngineType() const = 0;
    virtual string serializeConfig() const = 0;   // Save engine settings
    virtual void deserializeConfig(const string& data) = 0; // Load engine settings

    void setThreshold(double thresh);
    bool isActive() const;
    string getName() const;
};
#endif