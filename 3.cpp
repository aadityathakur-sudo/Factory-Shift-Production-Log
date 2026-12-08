
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

// Structure for shift details
struct Shift {
    int a, b, c, d;
};

// Function to add shift details
void addShift() {
    Shift s[50];
    int n, i;

    cout << "\nEnter number of shifts: ";
    cin >> n;

    if (n < 1 || n > 50) {
        cout << "Invalid number of shifts!";
        return;
    }

    ofstream f("production.txt", ios::app);

    if (!f) {
        cout << "File cannot be opened!";
        return;
    }

    for (i = 0; i < n; i++) {
        cout << "\nEnter line number: ";
        cin >> s[i].a;

        cout << "Units produced: ";
        cin >> s[i].b;

        cout << "Units rejected: ";
        cin >> s[i].c;

        cout << "Downtime minutes: ";
        cin >> s[i].d;

        if (s[i].a <= 0 || s[i].b <= 0 ||
            s[i].c < 0 || s[i].c > s[i].b ||
            s[i].d < 0) {
            cout << "Invalid details! Try again.\n";
            i--;
            continue;
        }

        f << s[i].a << " " << s[i].b << " "
          << s[i].c << " " << s[i].d << endl;
    }

    f.close();
    cout << "\nRecords saved successfully!\n";
}

// Function to display production report
void showReport() {
    Shift s[100], t;
    int n = 0, i, best = -1;
    string line, x;

    ifstream f("production.txt");

    if (!f) {
        cout << "\nNo records found!";
        return;
    }

    cout << "\n----- Production Report -----\n";

    while (getline(f, line)) {
        try {
            stringstream ss(line);

            if (!(ss >> t.a >> t.b >> t.c >> t.d)
                || (ss >> x))
                throw "Wrong record";

            if (t.a <= 0 || t.b <= 0 || t.c < 0 ||
                t.c > t.b || t.d < 0)
                throw "Invalid details";

            if (n == 100)
                throw "Record limit reached";

            s[n] = t;
            n++;
        }
        catch (const char* msg) {
            cout << "\nRecord skipped: " << msg << endl;
        }
    }

    f.close();

    if (n == 0) {
        cout << "\nNo valid records!";
        return;
    }

    for (i = 0; i < n; i++) {
        cout << "\nLine Number: " << s[i].a;
        cout << "\nProduced: " << s[i].b;
        cout << "\nRejected: " << s[i].c;
        cout << "\nGood Units: " << s[i].b - s[i].c;
        cout << "\nDowntime: " << s[i].d << " minutes";

        cout << "\nRejection Percentage: "
             << s[i].c * 100.0 / s[i].b << "%\n";

        if (best == -1 ||
            s[i].b - s[i].c > s[best].b - s[best].c)
            best = i;
    }

    cout << "\n----- Best Shift -----";
    cout << "\nLine Number: " << s[best].a;
    cout << "\nGood Units: "
         << s[best].b - s[best].c << endl;
}

// Main function
int main() {
    int ch;

    do {
        cout << "\n\n===== Factory Production Log =====";
        cout << "\n1. Add Shift";
        cout << "\n2. Show Report";
        cout << "\n3. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                addShift();
                break;

            case 2:
                showReport();
                break;

            case 3:
                cout << "\nThank You!";
                break;

            default:
                cout << "\nWrong choice!";
        }

    } while (ch != 3);

    return 0;
}
