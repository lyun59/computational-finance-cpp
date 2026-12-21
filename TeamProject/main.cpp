// [Member 5 | Yifan Song] Menu, input validation and error handling.
#include "EventStudy.h"

#include <algorithm>
#include <cctype>
#include <csignal>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace {

int readInteger(const string& text) {
    istringstream input(text);
    int number;
    char extra;
    if (!(input >> number) || input >> extra)
        throw invalid_argument("Enter a whole number.");
    return number;
}

string readAnswer(const char* label) {
    cout << label;
    string answer;
    if (!getline(cin, answer))
        throw runtime_error("Input closed.");
    return answer;
}

} // namespace

// [Member 5 | Yifan Song] Initialize the selected price mode and locate the data.
int main(int argc, char* argv[]) {
    signal(SIGPIPE, SIG_IGN);
    try {
        fre::DataMode mode = fre::DataMode::PreferCache;
        if (argc > 1) {
            const string option = argv[1];
            if (argc != 2 || (option != "--offline" && option != "--live" && option != "--help"))
                throw invalid_argument("Usage: ./eventstudy [--offline | --live]");
            if (option == "--help") {
                cout << "Usage: ./eventstudy [--offline | --live]\n";
                return 0;
            }
            mode = option == "--offline" ? fre::DataMode::Offline : fre::DataMode::Live;
        }

        const auto directory = filesystem::canonical("/proc/self/exe").parent_path();
        fre::EventStudy study(directory, mode);
        // [Member 5 | Yifan Song] Allow corrections and repeated runs in the same session.
        while (true) {
            cout << "\nFRE6883 Earnings Event Study\n"
                 << "1. Enter N and retrieve prices\n"
                 << "2. Show stock information\n"
                 << "3. Show group AAR and CAAR statistics\n"
                 << "4. Plot the three CAAR curves\n"
                 << "5. Show sector summary\n"
                 << "6. Exit\nChoice: ";
            string choice;
            if (!getline(cin, choice)) break;

            try {
                switch (readInteger(choice)) {
                case 1:
                    study.run(readInteger(readAnswer("Enter N [30,60]: ")));
                    break;
                case 2: {
                    istringstream input(readAnswer("Ticker: "));
                    string ticker;
                    getline(input >> ws, ticker);
                    const auto last = ticker.find_last_not_of(" \t\r");
                    if (last != string::npos) ticker.resize(last + 1);
                    transform(ticker.begin(), ticker.end(), ticker.begin(), [](unsigned char c) {
                        return static_cast<char>(toupper(c));
                    });
                    study.showStock(ticker);
                    break;
                }
                case 3:
                    study.showGroup(readInteger(readAnswer("Group [1=Beat, 2=Meet, 3=Miss]: ")));
                    break;
                case 4:
                    study.plot();
                    break;
                case 5:
                    study.showSectors();
                    break;
                case 6:
                    return 0;
                default:
                    cout << "Choose an option from 1 to 6.\n";
                }
            } catch (const exception& error) {
                cerr << error.what() << '\n';
            }
        }
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
