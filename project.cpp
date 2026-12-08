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