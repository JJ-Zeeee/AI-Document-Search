// AI-Powered Intelligent Search and Recommendation System
// Data Structures Semester Project, BS AI (Fall 2025 Batch), 3rd Semester, Section A, Air University, Fall 2026
//
// DSA_project.exe          opens the window
// DSA_project.exe --test   runs the test cases in the console

#include <fstream>
#include <iostream>
#include <string>
#include "App.h"
#include "tests.h"
using namespace std;

// Visual Studio and a double click start the program in different folders,
// so the data file is looked for in a few places.
string findDataFile() {
    string places[] = { "data/documents.txt", "../data/documents.txt", "../../data/documents.txt" };
    for (int i = 0; i < 3; i++) {
        ifstream file(places[i]);
        if (file)
            return places[i];
    }
    return "";
}

// Opens the window, or runs the tests
int main(int argc, char* argv[]) {
    string dataFile = findDataFile();
    if (dataFile.empty()) {
        cout << "data/documents.txt was not found." << endl;
        return 1;
    }

    if (argc > 1 && string(argv[1]) == "--test")
        return runTests(dataFile);

    App* app = new App();
    bool started = app->start(dataFile);
    if (started)
        app->run();
    delete app;
    return started ? 0 : 1;
}
