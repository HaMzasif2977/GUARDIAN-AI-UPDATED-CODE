#pragma once
#ifndef SUBMISSION_H
#define SUBMISSION_H
#include "FileMetadata.h"
#include <string>

class Submission {
private:
    string submissionID;
    string studentID;
    string assignmentID;
    string submissionTimestamp;
    FileMetadata metadata;
    string rawContent;

public:
    Submission();
    Submission(string subID, string stuID, string assignID, string timestamp);

    void loadFile(const string& filePath);
    string getContent() const;

    // File Handling Methods
    string serialize() const;
    void deserialize(const string& data);

    string getSubmissionID() const;
    string getStudentID() const;
    string getAssignmentID() const;
};
#endif