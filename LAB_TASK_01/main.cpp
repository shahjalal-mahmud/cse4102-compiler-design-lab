#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Returns true if the line is empty or contains only spaces/tabs
bool isBlankLine(const string &line) {
    for (int i = 0; i < (int)line.length(); i++) {
        if (line[i] != ' ' && line[i] != '\t') {
            return false;
        }
    }
    return true;
}

// Reads input until EOF, writes numbered lines and statistics to output
void analyzeSourceCode(ifstream &input, ofstream &output) {
    string line;
    int totalLines = 0;
    int nonEmptyLines = 0;
    int emptyLines = 0;
    int totalChars = 0;

    output << "========== SOURCE CODE ANALYSIS ==========" << endl;

    while (getline(input, line)) {
        // Remove '\r' (Windows line ending) so it is not counted
        if (!line.empty() && line[line.length() - 1] == '\r') {
            line.erase(line.length() - 1);
        }

        totalLines++;
        output << "Line " << totalLines << ": " << line << endl;

        totalChars += (int)line.length();   // spaces and tabs are counted

        if (isBlankLine(line)) {
            emptyLines++;
        } else {
            nonEmptyLines++;
        }
    }

    output << "========== STATISTICS ==========" << endl;
    output << "Total lines : " << totalLines << endl;
    output << "Non-empty lines : " << nonEmptyLines << endl;
    output << "Empty lines : " << emptyLines << endl;
    output << "Total characters : " << totalChars << endl;
}

int main() {
    ifstream input("input.txt");
    if (!input.is_open()) {
        cout << "Error: could not open input.txt. Make sure it is in the same folder as the program." << endl;
        return 1;
    }

    ofstream output("output.txt");
    if (!output.is_open()) {
        cout << "Error: could not create output.txt." << endl;
        input.close();
        return 1;
    }

    analyzeSourceCode(input, output);

    input.close();
    output.close();
    cout << "Analysis complete. See output.txt" << endl;
    return 0;
}