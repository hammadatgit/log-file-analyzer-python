#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>

using namespace std;

// Function to parse a single log line
void parseLogLine(const string& line, map<string, int>& logSummary, vector<string>& parsedLogs) {
    istringstream iss(line);
    string timestamp, severity, message;

    // Extract components from the log line
    iss >> timestamp >> severity; // Read timestamp and severity
    getline(iss, message);        // Read the rest as the message

    // Check if the severity level exists in the summary map
    if (logSummary.find(severity) != logSummary.end()) {
        logSummary[severity]++; // Increment count for this severity level
    }

    // Add the parsed log to the collection
    parsedLogs.push_back("Timestamp: " + timestamp + ", Severity: " + severity + ", Message: " + message);
}

// Function to analyze a log file
void analyzeLogFile(const string& inputFile, const string& outputFile) {
    ifstream logFile(inputFile);
    if (!logFile.is_open()) {
        cerr << "Error: Could not open file " << inputFile << endl;
        return;
    }

    // Data structures to hold analysis results
    map<string, int> logSummary = {{"INFO", 0}, {"WARN", 0}, {"ERROR", 0}};
    vector<string> parsedLogs;

    string line;
    while (getline(logFile, line)) {
        parseLogLine(line, logSummary, parsedLogs); // Parse each log line
    }

    logFile.close();

    // Write the summary and parsed logs to the output file
    ofstream reportFile(outputFile);
    if (!reportFile.is_open()) {
        cerr << "Error: Could not create file " << outputFile << endl;
        return;
    }

    // Write summary
    reportFile << "Log Summary:\n";
    for (const auto& entry : logSummary) {
        reportFile << entry.first << ": " << entry.second << endl;
    }
    reportFile << "\nDetailed Logs:\n";
    for (const auto& log : parsedLogs) {
        reportFile << log << endl;
    }

    reportFile.close();
    cout << "Log analysis complete. Report saved to " << outputFile << endl;
}

int main() {
    string inputFile, outputFile;

    // Input and output file names
    cout << "Enter the full path of the log file (e.g., C:\\Users\\PMLS\\Desktop\\sample.log): ";
    cin >> inputFile;
    cout << "Enter the full path of the output report file (e.g., C:\\Users\\PMLS\\Desktop\\report.txt): ";
    cin >> outputFile;

    // Analyze the log file
    analyzeLogFile(inputFile, outputFile);

    return 0;
}

