#pragma once
#include <iostream>
#include <unordered_map>
#include <queue>
#include <vector>
#include <stack>
#include <string>

using namespace std;

struct Log {
    string message;
};

struct Event {
    string name;
};

struct Alert {
    int priority;
    string message;

    bool operator<(const Alert& other) const {
        return priority < other.priority;
    }
};

struct KeyLocation {
    string location;
    string time;
};

class BaseSystem {
protected:
    unordered_map<string, bool> s;
    queue<Event> eventQueue;
    priority_queue<Alert> alertQueue;
    vector<Log> logs;
    vector<KeyLocation> locationHistory;
    stack<string> actionHistory;

public:
    BaseSystem() {
        s["car_ble_connected"] = false;
        s["phone_ble_connected"] = false;
        s["driver_seat_empty"] = false;

        s["door_FL_closed"] = true;
        s["door_FR_closed"] = true;
        s["door_RL_closed"] = true;
        s["door_RR_closed"] = true;

        s["lock_FL_engaged"] = false;
        s["lock_FR_engaged"] = false;
        s["lock_RL_engaged"] = false;
        s["lock_RR_engaged"] = false;

        locationHistory.push_back({"Home", "07:30 AM"});
    }

    bool allDoorsClosed() {
        return s["door_FL_closed"] && s["door_FR_closed"] &&
               s["door_RL_closed"] && s["door_RR_closed"];
    }

    bool allLocksEngaged() {
        return s["lock_FL_engaged"] && s["lock_FR_engaged"] &&
               s["lock_RL_engaged"] && s["lock_RR_engaged"];
    }

    bool atLeastOneDoorOpen() {
        return !allDoorsClosed();
    }

    bool atLeastOneDoorUnlocked() {
        return !allLocksEngaged();
    }

    bool keyLikelyInsideCar() {
        return s["car_ble_connected"] && s["driver_seat_empty"];
    }

    void updateBaseSensor(string name, bool value) {
        s[name] = value;

        eventQueue.push({"Sensor updated: " + name});
        logs.push_back({"Sensor updated: " + name + " = " + (value ? "TRUE" : "FALSE")});

        cout << "\nUpdated: " << name << " = " << (value ? "TRUE" : "FALSE") << endl;
    }

    void showStates() {
        cout << "\n--- Current Sensor States ---\n";

        for (auto &x : s) {
            cout << x.first << " : " << (x.second ? "TRUE" : "FALSE") << endl;
        }
    }

    void showLogs() {
        cout << "\n--- Logs ---\n";

        if (logs.empty()) {
            cout << "No logs available.\n";
            return;
        }

        for (const auto &log : logs) {
            cout << "- " << log.message << endl;
        }
    }

    void processEvents() {
        cout << "\n--- Event Queue ---\n";

        if (eventQueue.empty()) {
            cout << "No pending events.\n";
            return;
        }

        while (!eventQueue.empty()) {
            cout << "- " << eventQueue.front().name << endl;
            eventQueue.pop();
        }
    }

    void processAlerts() {
        cout << "\n--- Priority Alerts ---\n";

        if (alertQueue.empty()) {
            cout << "No alerts.\n";
            return;
        }

        while (!alertQueue.empty()) {
            cout << "- " << alertQueue.top().message << endl;
            alertQueue.pop();
        }
    }
};