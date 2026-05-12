#pragma once
#include "BaseSystem.h"

class FullyManualCarSystem : public BaseSystem {
public:
    void updateSensor(string name, bool value) {
        updateBaseSensor(name, value);
        evaluateRisk();
    }

    void evaluateRisk() {
        cout << "\n--- Fully Manual Car Risk Evaluation ---\n";

        if (keyLikelyInsideCar() && allDoorsClosed() && allLocksEngaged()) {
            cout << "CRITICAL WARNING: Key likely remained inside the car.\n";
            cout << "All doors are closed and all locks are engaged.\n";
            cout << "Manual system cannot forcefully block the lock.\n";
            cout << "Action: Trigger buzzer / LED / mobile alert.\n";

            alertQueue.push({3, "Critical lock-out risk in fully manual car."});
            logs.push_back({"Critical fully manual lock-out warning"});
            return;
        }

        if (keyLikelyInsideCar() && atLeastOneDoorOpen()) {
            cout << "PRE-LOCK WARNING: Key likely remained inside the car.\n";
            cout << "Closing final door may cause lock-out.\n";
            cout << "Action: Warn user before closing the door.\n";

            alertQueue.push({2, "Fully manual pre-lock warning."});
            logs.push_back({"Fully manual pre-lock warning"});
            return;
        }

        if (keyLikelyInsideCar() && allDoorsClosed() && atLeastOneDoorUnlocked()) {
            cout << "WARNING: Key likely remained inside the car.\n";
            cout << "Vehicle is not fully locked.\n";
            cout << "Unauthorized access may be possible.\n";

            alertQueue.push({2, "Fully manual partial security risk."});
            logs.push_back({"Fully manual partial security risk"});
            return;
        }
        if (!s["car_ble_connected"] && !s["phone_ble_connected"]) {
            cout << "WARNING: Key may be far from both car and user.\n";
            cout << "Action: Use last-seen location tracking.\n";

            logs.push_back({"Fully manual key far warning"});
            return;
        }


        cout << "No serious fully manual-system risk detected.\n";
    }
};