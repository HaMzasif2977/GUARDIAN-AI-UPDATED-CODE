#include "GuardianManager.h"
#include <iostream>
#include <limits>

using namespace std;

void showMenu() {
    cout << "\n========================================" << endl;
    cout << " GUARDIANAI - FILE HANDLING VERSION " << endl;
    cout << "========================================" << endl;
    cout << "1. Add Reference Material" << endl;
    cout << "2. Add New Submission" << endl;
    cout << "3. Run Plagiarism & AI Detection" << endl;
    cout << "4. View Reports" << endl;
    cout << "5. Save and Exit" << endl;
    cout << "========================================" << endl;
    cout << "Enter Choice: ";
}

int main() {
    GuardianManager manager;
    manager.initializeSystem(); // Task 5: Load Data

    int choice;
    while (true) {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 5) break;

        switch (choice) {
        case 1:
            manager.addReferenceInteractive();
            break;
        case 2:
            manager.addSubmissionInteractive();
            break;
        case 3:
            manager.runAnalysisOnAll();
            break;
        case 4:
            manager.viewReports();
            break;
        default:
            cout << "Invalid Option." << endl;
        }
    }

    manager.saveAllData(); // Task 5: Save Data
    cout << "Exiting GuardianAI. Goodbye!" << endl;
    return 0;
}