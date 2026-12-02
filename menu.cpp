
/*
 * Course: COEN 2210 - Introduction to Programming
 * Final Project: CoRe Data Analyzer
 * Description: Displays the main application menu.
 */

#include <iostream>
#include "menu.h"

using namespace std;

void displayMenu() {

    cout << "\nCoRe Data Analyzer APPLICATION\n";
    cout << "--------------------------\n";
    cout << "1. Display Data Frame\n";
    cout << "2. Display an observation\n";
    cout << "3. Add an observation\n";
    cout << "4. Delete an observation\n";
    cout << "5. Find observation by state\n";
    cout << "6. Find observation by county\n";
    cout << "7. Save observation to file\n";
    cout << "8. Load observation from file\n";
    cout << "9. Create Histogram (Bonus)\n";
    cout << "10. Calculate Measures of Central Tendency\n";
    cout << "11. Exit application\n";
    cout << "--------------------------\n";
    cout << "Enter option number: ";
}
