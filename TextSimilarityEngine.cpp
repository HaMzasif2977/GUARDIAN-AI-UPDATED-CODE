#include "TextSimilarityEngine.h"
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

TextSimilarityEngine::TextSimilarityEngine() {
    minTokenLength = 3;
    engineName = "TextSimilarity";
    referenceCount = 0;
}

// Helper to split string into lowercase words
struct WordList {
    string words[1000];
    int count;
};

WordList tokenize(const string& text) {
    WordList list;
    list.count = 0;
    istringstream stream(text);
    string word;
    while (stream >> word) {
        word.erase(remove_if(word.begin(), word.end(), ::ispunct), word.end());
        if (word.length() >= 3) {
            transform(word.begin(), word.end(), word.begin(), ::tolower);
            if (list.count < 1000) {
                list.words[list.count] = word;
                list.count++;
            }
        }
    }
    return list;
}

double calculateJaccard(const string& text1, const string& text2) {
    WordList list1 = tokenize(text1);
    WordList list2 = tokenize(text2);
    if (list1.count == 0 || list2.count == 0) return 0.0;

    int intersection = 0;
    for (int i = 0; i < list1.count; i++) {
        for (int j = 0; j < list2.count; j++) {
            if (list1.words[i] == list2.words[j]) {
                intersection++;
                break;
            }
        }
    }
    int unionSize = list1.count + list2.count - intersection;
    if (unionSize == 0) return 0.0;
    return (double)intersection / (double)unionSize;
}

void TextSimilarityEngine::addReference(const string& id, const string& content) {
    if (referenceCount < 50) {
        referenceDatabase[referenceCount].id = id;
        referenceDatabase[referenceCount].content = content;
        referenceCount++;
    }
}

AnalysisReport TextSimilarityEngine::analyze(const Submission& sub) {
    AnalysisReport report;
    string subContent = sub.getContent();
    double maxSimilarity = 0.0;
    string matchedSource = "None";

    for (int i = 0; i < referenceCount; i++) {
        double sim = calculateJaccard(subContent, referenceDatabase[i].content);
        if (sim > maxSimilarity) {
            maxSimilarity = sim;
            matchedSource = referenceDatabase[i].id;
        }
    }

    double riskScore = maxSimilarity * 100;
    report.setRiskScore(riskScore);
    if (riskScore > 50) {
        report.addFlaggedSegment("High similarity with: " + matchedSource);
    }
    report.generateVerdict();
    return report;
}

string TextSimilarityEngine::getEngineType() const {
    return "TextSimilarity";
}

string TextSimilarityEngine::serializeConfig() const {
    // Format: TYPE|Threshold|Enabled
    return "TEXT_ENGINE|" + to_string(confidenceThreshold) + "|" + (isEnabled ? "1" : "0");
}

void TextSimilarityEngine::deserializeConfig(const string& data) {
    stringstream ss(data);
    string token;
    getline(ss, token, '|'); // Skip Type
    string threshStr;
    getline(ss, threshStr, '|');
    confidenceThreshold = stod(threshStr);
    string enabledStr;
    getline(ss, enabledStr, '|');
    isEnabled = (enabledStr == "1");
}

string TextSimilarityEngine::serializeReferences() const {
    string allRefs = "";
    for (int i = 0; i < referenceCount; i++) {
        // Format: ID|Content (Note: Content should not have newlines for simple parsing)
        allRefs += referenceDatabase[i].id + "|" + referenceDatabase[i].content + "\n";
    }
    return allRefs;
}

void TextSimilarityEngine::loadReferences(const string& data) {
    istringstream stream(data);
    string line;
    while (getline(stream, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, content;
        getline(ss, id, '|');
        getline(ss, content, '|'); // Assuming content is rest of line
        // Note: If content has '|', this simple parser breaks. For lab simplicity, we assume no '|' in content.
        addReference(id, content);
    }
}
