#pragma once
#include <iostream>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <unordered_map>
#include <queue>
#include <vector>
#include <string>

using namespace std;

struct Log {
    string time;
    string message;
};

struct Event {
    string name;
    string time;
};

class BaseSystem {
protected:
    unordered_map<string, bool> s;
    queue<Event> eventQueue;
    vector<Log> logs;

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
    string getCurrentTime() {

        time_t now = time(0);

        tm *ltm = localtime(&now);

        stringstream ss;

        ss << setfill('0')
        << setw(2) << ltm->tm_mday << "/"
        << setw(2) << 1 + ltm->tm_mon << "/"
        << 1900 + ltm->tm_year << " ";

        ss << setw(2) << ltm->tm_hour << ":"
        << setw(2) << ltm->tm_min << ":"
        << setw(2) << ltm->tm_sec;

        return ss.str();
    }
    string getFriendlySensorMessage(string name, bool value) {

        if (name == "door_FL_closed")
            return value ?
                "Front-left door closed" :
                "Front-left door opened";

        if (name == "door_FR_closed")
            return value ?
                "Front-right door closed" :
                "Front-right door opened";

        if (name == "door_RL_closed")
            return value ?
                "Rear-left door closed" :
                "Rear-left door opened";

        if (name == "door_RR_closed")
            return value ?
                "Rear-right door closed" :
                "Rear-right door opened";

        if (name == "car_ble_connected")
            return value ?
                "Car BLE connected" :
                "Car BLE disconnected";

        if (name == "phone_ble_connected")
            return value ?
                "Phone BLE connected" :
                "Phone BLE disconnected";

        if (name == "driver_seat_empty")
            return value ?
                "Driver seat empty" :
                "Driver seat occupied";

        return name + " changed";
   }

    void updateBaseSensor(string name, bool value) {
        s[name] = value;

        eventQueue.push({getCurrentTime(),"Sensor updated: " + name + " = " + (value ? "TRUE" : "FALSE")});
        logs.push_back({getCurrentTime(), getFriendlySensorMessage(name,value)});

        cout << "\nUpdated: " << name << " = " << (value ? "TRUE" : "FALSE") << endl;
    }

    
    void showLogs() {

        cout << "\n--- Logs / History\n";

        if (logs.empty()) {
            cout << "No logs available.\n";
            return;
        }

        for (int i = logs.size() - 1; i >= 0; i--) {

            cout << "[" << logs[i].time << "] ";
            cout << logs[i].message << endl;
        }
    }

    void processEvents() {
        cout << "\n--- Event Queue ---\n";

        if (eventQueue.empty()) {
            cout << "No pending events.\n";
            return;
        }

        while (!eventQueue.empty()) {
            cout << "- [" << eventQueue.front().time << "] "
                << eventQueue.front().name << endl;

            eventQueue.pop();
        }
  }

    
};