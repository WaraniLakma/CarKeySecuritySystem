#pragma once
#include "BaseSystem.h"

class SemiModernCarSystem : public BaseSystem {
private:
    bool centralizedLockTriggered;
    bool remoteLockButtonPressed;
    bool remoteBatteryLow;
    bool remoteSignalUnreliable;

public:
    SemiModernCarSystem() {
        centralizedLockTriggered = false;
        remoteLockButtonPressed = false;
        remoteBatteryLow = false;
        remoteSignalUnreliable = false;
    }

    void updateSensor(string name, bool value) {
        updateBaseSensor(name, value);
        evaluateRisk();
    }

    void triggerCentralizedLock(bool value) {
        centralizedLockTriggered = value;

        if (value) {
            cout << "\nCentral lock activated = TRUE\n";

            s["lock_FL_engaged"] = true;
            s["lock_FR_engaged"] = true;
            s["lock_RL_engaged"] = true;
            s["lock_RR_engaged"] = true;

            if (remoteBatteryLow) {
                cout << "WARNING: Remote battery is weak.\n";
            }

            if (remoteSignalUnreliable) {
                cout << "WARNING: Remote signal unreliable.\n";
            }

            logs.push_back({"Centralized locking activated"});
        }
        else {
            cout << "\nCentral lock deactivated = TRUE\n";

            s["lock_FL_engaged"] = false;
            s["lock_FR_engaged"] = false;
            s["lock_RL_engaged"] = false;
            s["lock_RR_engaged"] = false;

            logs.push_back({"Centralized locking deactivated"});
        }

        evaluateRisk();
    }

    void setRemoteBatteryLow(bool value) {
        remoteBatteryLow = value;
        cout << "Remote battery low = " << (value ? "TRUE" : "FALSE") << endl;
        if (value) {
            cout << "WARNING: Remote battery is weak.\n";
        }    
        logs.push_back({"Remote battery low = " + string(value ? "TRUE" : "FALSE")});
        evaluateRisk();
    }

    void setRemoteSignalUnreliable(bool value) {
        remoteSignalUnreliable = value;

        cout << "Remote signal unreliable = " << (value ? "TRUE" : "FALSE") << endl;

        if (value==true) {
            s["car_ble_connected"] = false;
            s["phone_ble_connected"] = false;

            cout << "WARNING: Remote signal unreliable.\n";
            cout << "Car BLE receiver disconnected = FALSE\n";
            cout << "Phone BLE receiver disconnected = FALSE\n";

            logs.push_back({"Remote signal unreliable"});
            logs.push_back({"Car BLE automatically disconnected"});
            logs.push_back({"Phone BLE automatically disconnected"});
        }

        evaluateRisk();
    }

    void evaluateRisk() {
        evaluateCentralizedLockRisk();
    }

    void evaluateCentralizedLockRisk() {
        cout << "\n--- Semi-Modern Central Locking Risk Evaluation ---\n";

        if (keyLikelyInsideCar()) {
            if (allDoorsClosed() && allLocksEngaged()) {
                cout << "CRITICAL WARNING: Key likely remained inside vehicle.\n";
                cout << "Central locking request should be blocked.\n";
                cout << "Action: Prevent actuator locking + trigger alert.\n";

                alertQueue.push({3, "Central lock blocked due to key-inside risk."});
                logs.push_back({"Central lock blocked"});
                return;
            }

            if (atLeastOneDoorOpen()) {
                cout << "PRE-LOCK WARNING: Key likely remained inside vehicle.\n";
                cout << "Closing final door may cause lock-out.\n";

                alertQueue.push({2, "Central pre-lock warning."});
                logs.push_back({"Central pre-lock warning"});
                return;
            }
        }


        if (remoteSignalUnreliable && !s["phone_ble_connected"] && !s["car_ble_connected"]) {
            cout << "CRITICAL WARNING: Remote signal is unreliable.\n";
            cout << "BLE tracking has failed in both car and phone.\n";
            cout << "Lost-key recovery using BLE is not available.\n";
            cout << "Before leaving, make sure you physically have the key.\n";
            cout << "If the car is already locked and the key is inside, manual recovery may be difficult.\n";
            cout << "Please verify lock confirmation manually.\n";

            alertQueue.push({2, "Remote signal unreliable warning."});
            logs.push_back({"Remote signal warning"});
            return;
        }
  
        if (!s["phone_ble_connected"] && remoteBatteryLow ) {
            cout << "Remote battery is weak.\n";
            cout << "The key may be outside BLE detection range.\n";
            cout << "Signal reliability is still acceptable.\n";
            cout << "BLE tracking may become unstable if battery level drops further.\n";
            cout << "Please check the key location and replace the remote battery soon.\n";
            cout << "Last seen location data may help recover the key.\n";

            alertQueue.push({3, "Remote BLE tracking unavailable."});
            logs.push_back({"Remote BLE tracking unavailable"});
            return;
        }
        if (remoteBatteryLow && !remoteSignalUnreliable && s["phone_ble_connected"]) {
            cout << "WARNING: Remote battery is weak.\n";
            cout << "Still Vehicle can be locked successfully.\n";
            cout << "Use manual key blade if battery dies.\n";

            alertQueue.push({2, "Remote battery low warning."});
            logs.push_back({"Remote battery low warning"});
            return;
        }




        cout << "No serious central-locking risk detected.\n";
        cout << "No serious remote-system risk detected.\n";
    }
};