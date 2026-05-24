#include "GuardianManager.h"
#include <string>

using namespace std;

GuardianManager::GuardianManager() {
    textEngine = new TextSimilarityEngine();
    aiEngine = new AIPatternEngine();
    submissionCount = 0;
    reportCount = 0;
}

GuardianManager::~GuardianManager() {
    delete textEngine;
    delete aiEngine;
}

void GuardianManager::initializeSystem() {
    cout << "GuardianAI System Initialized..." << endl;
    loadAllData(); // Task 5: Load at start
}

// --- FILE SAVING (Task 2 & 6) ---
void GuardianManager::saveAllData() {
    try {
        saveSubmissions();
        saveReports();
        saveEngineConfigs();
        saveReferences();
        cout << "All data saved successfully." << endl;
    }
    catch (const exception& e) {
        cerr << "Error saving data: " << e.what() << endl;
    }
}

void GuardianManager::saveSubmissions() {
    ofstream file("submissions.txt");
    if (!file.is_open()) throw runtime_error("Could not open submissions.txt");
    for (int i = 0; i < submissionCount; i++) {
        file << submissions[i].serialize() << endl;
    }
    file.close();
}

void GuardianManager::saveReports() {
    ofstream file("reports.txt");
    if (!file.is_open()) throw runtime_error("Could not open reports.txt");
    for (int i = 0; i < reportCount; i++) {
        file << reports[i].serialize() << endl;
    }
    file.close();
}

void GuardianManager::saveEngineConfigs() {
    ofstream file("engines.txt");
    if (!file.is_open()) throw runtime_error("Could not open engines.txt");
    file << textEngine->serializeConfig() << endl;
    file << aiEngine->serializeConfig() << endl;
    file.close();
}

void GuardianManager::saveReferences() {
    ofstream file("references.txt");
    if (!file.is_open()) throw runtime_error("Could not open references.txt");
    file << textEngine->serializeReferences();
    file.close();
}

// --- FILE LOADING (Task 3 & 6) ---
void GuardianManager::loadAllData() {
    try {
        loadSubmissions();
        loadReports();
        loadEngineConfigs();
        loadReferences();
        cout << "Data loaded from previous session." << endl;
    }
    catch (const exception& e) {
        cout << "No existing data found. Starting fresh." << endl;
    }
}

void GuardianManager::loadSubmissions() {
    ifstream file("submissions.txt");
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        if (submissionCount < 50) {
            submissions[submissionCount].deserialize(line);
            submissionCount++;
        }
    }
    file.close();
}

void GuardianManager::loadReports() {
    ifstream file("reports.txt");
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        if (reportCount < 50) {
            reports[reportCount].deserialize(line);
            reportCount++;
        }
    }
    file.close();
}

void GuardianManager::loadEngineConfigs() {
    ifstream file("engines.txt");
    if (!file.is_open()) return;
    string line;
    // Load Text Engine Config
    if (getline(file, line)) {
        textEngine->deserializeConfig(line);
    }
    // Load AI Engine Config
    if (getline(file, line)) {
        aiEngine->deserializeConfig(line);
    }
    file.close();
}

void GuardianManager::loadReferences() {
    ifstream file("references.txt");
    if (!file.is_open()) return;
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    textEngine->loadReferences(content);
    file.close();
}

// --- INTERACTIVE METHODS ---

void GuardianManager::addSubmissionInteractive() {
    string subID, stuID, assignID, content;
    cout << "Enter Submission ID: "; cin >> subID;
    cout << "Enter Student ID: "; cin >> stuID;
    cout << "Enter Assignment ID: "; cin >> assignID;

    cout << "Enter Content (Single Line for simplicity): ";
    cin.ignore();
    getline(cin, content);

    Submission sub(subID, stuID, assignID, "2026-05-22");
    // In a real app, we'd save content to a file. Here we store it in memory/object.
    // For serialization demo, we assume content is short.

    if (submissionCount < 50) {
        submissions[submissionCount] = sub;
        // Hack to set content for serialization since constructor didn't take it
        // In a real scenario, loadFile would be used.
        // For this lab, we'll just let the user know content isn't persisted fully in this simple version
        // OR we can modify Submission to accept content in constructor.
        // Let's assume the user enters short text.
        submissions[submissionCount].loadFile("dummy.txt"); // Placeholder
        // Actually, let's just store it in a temp file to be consistent with previous code
        ofstream temp("temp_sub.txt"); temp << content; temp.close();
        submissions[submissionCount].loadFile("temp_sub.txt");

        submissionCount++;
    }
    cout << "Submission Added." << endl;
}

void GuardianManager::addReferenceInteractive() {
    string id, content;
    cout << "Enter Reference ID: "; cin >> id;
    cout << "Enter Reference Text: ";
    cin.ignore();
    getline(cin, content);
    textEngine->addReference(id, content);
    cout << "Reference Added." << endl;
}

void GuardianManager::runAnalysisOnAll() {
    cout << "\n--- STARTING ANALYSIS ---" << endl;
    reportCount = 0;

    for (int i = 0; i < submissionCount; i++) {
        Submission& sub = submissions[i];
        cout << "Analyzing: " << sub.getSubmissionID() << "..." << endl;

        // Polymorphic Analysis
        AnalysisReport textReport = textEngine->analyze(sub);
        AnalysisReport aiReport = aiEngine->analyze(sub);

        // Combine Scores
        double textScore = 0;
        if (textReport.getVerdict() == "Plagiarized") textScore = 100;
        else if (textReport.getVerdict() == "Suspicious") textScore = 50;

        double aiScore = 0;
        if (aiReport.getVerdict() == "Plagiarized") aiScore = 100;
        else if (aiReport.getVerdict() == "Suspicious") aiScore = 50;

        double finalScore = (textScore * 0.7) + (aiScore * 0.3);

        AnalysisReport finalReport;
        finalReport.setSubmissionID(sub.getSubmissionID());
        finalReport.setRiskScore(finalScore);
        finalReport.generateVerdict();

        if (textReport.getVerdict() != "Clean") finalReport.addFlaggedSegment("Plagiarism: " + textReport.getVerdict());
        if (aiReport.getVerdict() != "Clean") finalReport.addFlaggedSegment("AI: " + aiReport.getVerdict());

        if (reportCount < 50) {
            reports[reportCount] = finalReport;
            reportCount++;
        }
    }
    cout << "--- ANALYSIS COMPLETE ---" << endl;
}

void GuardianManager::viewReports() {
    if (reportCount == 0) {
        cout << "No reports generated." << endl;
        return;
    }
    cout << "\n========================================" << endl;
    cout << " INTEGRITY REPORTS " << endl;
    cout << "========================================" << endl;
    for (int i = 0; i < reportCount; ++i) {
        cout << "Sub ID: " << reports[i].getSubmissionID() << endl;
        cout << "Verdict: " << reports[i].getVerdict() << endl;
        cout << "Risk Score: " << fixed << setprecision(2) << reports[i].getRiskScore() << "%" << endl;
        cout << "----------------------------------------" << endl;
    }
}