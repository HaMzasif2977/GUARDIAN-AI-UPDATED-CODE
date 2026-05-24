#include "AnalysisReport.h"
#include <sstream>

AnalysisReport::AnalysisReport() {
    overallRiskScore = 0;
    verdict = "Clean";
    segmentCount = 0;
}

void AnalysisReport::generateVerdict() {
    if (overallRiskScore >= 80) verdict = "Plagiarized";
    else if (overallRiskScore >= 40) verdict = "Suspicious";
    else verdict = "Clean";
}

void AnalysisReport::addFlaggedSegment(const string& segment) {
    if (segmentCount < 10) {
        flaggedSegments[segmentCount] = segment;
        segmentCount++;
    }
}

string AnalysisReport::getVerdict() const { return verdict; }
void AnalysisReport::setRiskScore(double score) { overallRiskScore = score; }
double AnalysisReport::getRiskScore() { return overallRiskScore; }
void AnalysisReport::setSubmissionID(string id) { submissionID = id; }
string AnalysisReport::getSubmissionID() const { return submissionID; }

string AnalysisReport::serialize() const {
    // Format: ReportID|SubID|Score|Verdict|Date
    // Simplified: We won't save flagged segments in this simple version to avoid complex parsing
    return reportID + "|" + submissionID + "|" + to_string(overallRiskScore) + "|" + verdict + "|" + generationDate;
}

void AnalysisReport::deserialize(const string& data) {
    stringstream ss(data);
    getline(ss, reportID, '|');
    getline(ss, submissionID, '|');
    string scoreStr;
    getline(ss, scoreStr, '|');
    overallRiskScore = stod(scoreStr);
    getline(ss, verdict, '|');
    getline(ss, generationDate, '|');
}