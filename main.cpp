#include "CalculatorSession.hpp"

#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <string>

using namespace std;

int run() {
    CalculatorSession session;
    cout.imbue(locale::classic());
    cout << setprecision(numeric_limits<long double>::max_digits10);
    cout << "Calculator. Enter help, history or q. Angles are in degrees.\n";
    cout << "> " << flush;

    string line;
    while (getline(cin, line)) {
        const auto first = line.find_first_not_of(" \t\r");
        if (first == string::npos) {
            cout << "> " << flush;
            continue;
        }
        line = line.substr(first, line.find_last_not_of(" \t\r") - first + 1);
        if (line == "q") {
            break;
        }
        if (line == "help") {
            cout << "8 + 2 | 8 - 2 | 8 * 2 | 8 / 2\n"
                 << "sqrt 9 | log 8 2\n"
                 << "2 ^ 10 | 16 ^ 0.5 | 2 ^ -3\n"
                 << "sin 30 | cos 60 | tg 45 | ctg 45\n"
                 << "200 % 15 = 30 | 200 - 15% = 170 | 200 + 15% = 230\n"
                 << "200 * 15% = 30 | 200 / 25% = 800\n"
                 << "Use a decimal point. Enter history or q.\n";
        } else if (line == "history") {
            cout << "History entries: " << session.history().size() << '\n';
            for (const auto& calculation : session.history()) {
                cout << calculation.expression << " = " << calculation.result << '\n';
            }
        } else {
            try {
                const long double result = session.calculate(line);
                cout << "= " << result << '\n';
            } catch (const exception& error) {
                cout << "Error: " << error.what() << '\n';
            }
        }
        cout << "> " << flush;
    }
    return 0;
}

int main() {
    return run();
}
