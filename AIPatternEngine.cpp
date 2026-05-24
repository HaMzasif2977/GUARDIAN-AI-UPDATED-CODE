#include "AIPatternEngine.h"
#include <algorithm>
#include <cctype>
#include <sstream>

using namespace std;

AIPatternEngine::AIPatternEngine() {
    engineName = "AIPattern";
    aiMarkerKeywords[0] = "delve";
    aiMarkerKeywords[1] = "testament";
    aiMarkerKeywords[2] = "landscape";
    aiMarkerKeywords[3] = "crucial";
    aiMarkerKeywords[4] = "underscore";
    aiMarkerKeywords[5] = "meticulous";
    aiMarkerKeywords[6] = "in conclusion";
    aiMarkerKeywords[7] = "it is important to note";
    keywordCount = 8;
}

bool AIPatternEngine::containsUniformStructure(const string& text) {
    int count = 0;
    string lowerText = text;
    transform(lowerText.begin(), lowerText.end(), lowerText.begin(), ::tolower);

    for (int i = 0; i < keywordCount; i++) {
        if (lowerText.find(aiMarkerKeywords[i]) != string::npos) {
            count++;
        }
    }
    return count > 2;
}

double AIPatternEngine::computePerplexity(const string& text) {
    if (text.length() < 50) return 100;
    return 50.0;
}

AnalysisReport AIPatternEngine::analyze(const Submission& sub) {
    AnalysisReport report;
    string content = sub.getContent();

    bool isUniform = containsUniformStructure(content);
    double perplexity = computePerplexity(content);

    double riskScore = 0.0;
    if (isUniform) riskScore += 40;
    if (perplexity < 60) riskScore += 30;

    report.setRiskScore(riskScore);
    if (isUniform) {
        report.addFlaggedSegment("Detected uniform structure typical of AI.");
    }
    report.generateVerdict();
    return report;
}

string AIPatternEngine::getEngineType() const {
    return "AIPattern";
}

string AIPatternEngine::serializeConfig() const {
    return "AI_ENGINE|" + to_string(confidenceThreshold) + "|" + (isEnabled ? "1" : "0");
}

void AIPatternEngine::deserializeConfig(const string& data) {
    stringstream ss(data);
    string token;
    getline(ss, token, '|');
    string threshStr;
    getline(ss, threshStr, '|');
    confidenceThreshold = stod(threshStr);
    string enabledStr;
    getline(ss, enabledStr, '|');
    isEnabled = (enabledStr == "1");
}