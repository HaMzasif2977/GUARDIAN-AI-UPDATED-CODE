#pragma once
#ifndef GUARDIANMANAGER_H
#define GUARDIANMANAGER_H

#include "Submission.h"
#include "AnalysisReport.h"
#include "TextSimilarityEngine.h"
#include "AIPatternEngine.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

class GuardianManager {
private:
    Submission submissions[50];
    int submissionCount;

    AnalysisReport reports[50];
    int reportCount;

    TextSimilarityEngine* textEngine;
    AIPatternEngine* aiEngine;

public:
    GuardianManager();
    ~GuardianManager();

    void initializeSystem();

    // File Handling (Task 2, 3, 5, 6)
    void saveAllData();
    void loadAllData();
    void saveSubmissions();
    void loadSubmissions();
    void saveReports();
    void loadReports();
    void saveEngineConfigs();
    void loadEngineConfigs();
    void saveReferences(); // Specific to Text Engine
    void loadReferences(); // Specific to Text Engine

    // Interactive Methods
    void addSubmissionInteractive();
    void addReferenceInteractive();
    void runAnalysisOnAll();
    void viewReports();
};

#endif