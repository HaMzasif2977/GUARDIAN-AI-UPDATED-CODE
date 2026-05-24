#pragma once
#ifndef ANALYSISREPORT_H
#define ANALYSISREPORT_H
#include <string>
#include <fstream>
using namespace std;

class AnalysisReport {
private:
    string reportID;
    string submissionID;
    double overallRiskScore;
    string verdict;
    string generationDate;
    string flaggedSegments[10];
    int segmentCount;

public:
    AnalysisReport();
    void generateVerdict();
    void addFlaggedSegment(const string& segment);
    string getVerdict() const;
    void setRiskScore(double score);
    double getRiskScore();
    void setSubmissionID(string id);
    string getSubmissionID() const;

    // File Handling
    string serialize() const;
    void deserialize(const string& data);
};
#endif

