#include "Submission.h"
#include <fstream>
#include <sstream>

Submission::Submission() {}

Submission::Submission(string subID, string stuID, string assignID, string timestamp) {
    submissionID = subID;
    studentID = stuID;
    assignmentID = assignID;
    submissionTimestamp = timestamp;
}

void Submission::loadFile(const string& filePath) {
    ifstream file(filePath);
    string line;
    while (getline(file, line)) {
        rawContent += line + "\n";
    }
    file.close();
}

string Submission::getContent() const {
    return rawContent;
}

string Submission::serialize() const {
    // Format: SubID|StudentID|AssignID|Timestamp|Content(First 100 chars for simplicity)
    // Note: Storing full content in a delimited file is tricky. We'll store a truncated version or assume single-line content for this lab simplification.
    string safeContent = rawContent.substr(0, 100);
    // Remove newlines to keep format simple
    for (char& c : safeContent) if (c == '\n') c = ' ';

    return submissionID + "|" + studentID + "|" + assignmentID + "|" + submissionTimestamp + "|" + safeContent;
}

void Submission::deserialize(const string& data) {
    stringstream ss(data);
    getline(ss, submissionID, '|');
    getline(ss, studentID, '|');
    getline(ss, assignmentID, '|');
    getline(ss, submissionTimestamp, '|');
    getline(ss, rawContent, '|');
}

string Submission::getSubmissionID() const { return submissionID; }
string Submission::getStudentID() const { return studentID; }
string Submission::getAssignmentID() const { return assignmentID; }