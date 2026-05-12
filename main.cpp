#include <iostream>
#include <ctime>
#include <cstdlib>
#include "MenuSystem.h"

using namespace std;

int main() {
    srand(time(0));

    int choice;

    do {
        cout << "\n\n=== Vehicle Lock Security System ===\n";
        cout << "1. Fully Manual Car System\n";
        cout << "2. Semi-Modern Car System\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                runFullyManualSystem();
                break;

            case 2:
                runSemiModernSystem();
                break;

            case 0:
                cout << "Exiting system.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}