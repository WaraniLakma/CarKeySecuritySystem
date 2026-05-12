#include <iostream>
#include <limits>
#include "MenuSystem.h"
#include "FullyManualCarSystem.h"
#include "SemiModernCarSystem.h"

using namespace std;

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// runFullyManualSystem() function here
void runFullyManualSystem() {
    FullyManualCarSystem car;
    int ch;

    do {
        cout << "\n\n=== Fully Manual Car System ===\n";

        cout << "1. Car BLE CONNECTED\n";
        cout << "2. Car BLE DISCONNECTED\n";
        cout << "3. Phone BLE CONNECTED\n";
        cout << "4. Phone BLE DISCONNECTED\n";
        cout << "5. Driver seat EMPTY\n";
        cout << "6. Driver seat OCCUPIED\n";

        cout << "7. FL door CLOSED\n";
        cout << "8. FL door OPEN\n";
        cout << "9. FR door CLOSED\n";
        cout << "10. FR door OPEN\n";
        cout << "11. RL door CLOSED\n";
        cout << "12. RL door OPEN\n";
        cout << "13. RR door CLOSED\n";
        cout << "14. RR door OPEN\n";

        cout << "15. FL lock ENGAGED\n";
        cout << "16. FL lock NOT ENGAGED\n";
        cout << "17. FR lock ENGAGED\n";
        cout << "18. FR lock NOT ENGAGED\n";
        cout << "19. RL lock ENGAGED\n";
        cout << "20. RL lock NOT ENGAGED\n";
        cout << "21. RR lock ENGAGED\n";
        cout << "22. RR lock NOT ENGAGED\n";

        cout << "23. Show states\n";
        cout << "24. Show logs\n";
        cout << "25. Show events\n";
        cout << "26. Show alerts\n";
        cout << "0. Back\n";

        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {

            case 1:
                car.updateSensor("car_ble_connected", true);
                break;

            case 2:
                car.updateSensor("car_ble_connected", false);
                break;

            case 3:
                car.updateSensor("phone_ble_connected", true);
                break;

            case 4:
                car.updateSensor("phone_ble_connected", false);
                break;

            case 5:
                car.updateSensor("driver_seat_empty", true);
                break;

            case 6:
                car.updateSensor("driver_seat_empty", false);
                break;

            case 7:
                car.updateSensor("door_FL_closed", true);
                break;

            case 8:
                car.updateSensor("door_FL_closed", false);
                break;

            case 9:
                car.updateSensor("door_FR_closed", true);
                break;

            case 10:
                car.updateSensor("door_FR_closed", false);
                break;

            case 11:
                car.updateSensor("door_RL_closed", true);
                break;

            case 12:
                car.updateSensor("door_RL_closed", false);
                break;

            case 13:
                car.updateSensor("door_RR_closed", true);
                break;

            case 14:
                car.updateSensor("door_RR_closed", false);
                break;

            case 15:
                car.updateSensor("lock_FL_engaged", true);
                break;

            case 16:
                car.updateSensor("lock_FL_engaged", false);
                break;

            case 17:
                car.updateSensor("lock_FR_engaged", true);
                break;

            case 18:
                car.updateSensor("lock_FR_engaged", false);
                break;

            case 19:
                car.updateSensor("lock_RL_engaged", true);
                break;

            case 20:
                car.updateSensor("lock_RL_engaged", false);
                break;

            case 21:
                car.updateSensor("lock_RR_engaged", true);
                break;

            case 22:
                car.updateSensor("lock_RR_engaged", false);
                break;

            case 23:
                car.showStates();
                break;

            case 24:
                car.showLogs();
                break;

            case 25:
                car.processEvents();
                break;

            case 26:
                car.processAlerts();
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice.\n";
        }

        if (ch != 0)
            pauseScreen();

    } while (ch != 0);
}

// runSemiModernSystem() function here
void runSemiModernSystem() {
    SemiModernCarSystem car;
    int ch;

    do {
        cout << "\n\n=== Semi-Modern Car System ===\n";

        cout << "1. Car BLE CONNECTED\n";
        cout << "2. Car BLE DISCONNECTED\n";
        cout << "3. Phone BLE CONNECTED\n";
        cout << "4. Phone BLE DISCONNECTED\n";
        cout << "5. Driver seat EMPTY\n";
        cout << "6. Driver seat OCCUPIED\n";

        cout << "7. FL door CLOSED\n";
        cout << "8. FL door OPEN\n";
        cout << "9. FR door CLOSED\n";
        cout << "10. FR door OPEN\n";
        cout << "11. RL door CLOSED\n";
        cout << "12. RL door OPEN\n";
        cout << "13. RR door CLOSED\n";
        cout << "14. RR door OPEN\n";

        cout << "15. Centralized Lock Activated\n";
        cout << "16. Centralized Lock Deactivated\n";

        cout << "17. Remote battery LOW\n";
        cout << "18. Remote signal UNRELIABLE\n";

        cout << "19. Show states\n";
        cout << "20. Show logs\n";
        cout << "21. Show events\n";
        cout << "22. Show alerts\n";
        cout << "0. Back\n";

        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {

            case 1:
                car.updateSensor("car_ble_connected", true);
                break;

            case 2:
                car.updateSensor("car_ble_connected", false);
                break;

            case 3:
                car.updateSensor("phone_ble_connected", true);
                break;

            case 4:
                car.updateSensor("phone_ble_connected", false);
                break;

            case 5:
                car.updateSensor("driver_seat_empty", true);
                break;

            case 6:
                car.updateSensor("driver_seat_empty", false);
                break;

            case 7:
                car.updateSensor("door_FL_closed", true);
                break;

            case 8:
                car.updateSensor("door_FL_closed", false);
                break;

            case 9:
                car.updateSensor("door_FR_closed", true);
                break;

            case 10:
                car.updateSensor("door_FR_closed", false);
                break;

            case 11:
                car.updateSensor("door_RL_closed", true);
                break;

            case 12:
                car.updateSensor("door_RL_closed", false);
                break;

            case 13:
                car.updateSensor("door_RR_closed", true);
                break;

            case 14:
                car.updateSensor("door_RR_closed", false);
                break;

            case 15:
                car.triggerCentralizedLock(true);
                break;

            case 16:
                car.triggerCentralizedLock(false);
                break;

            case 17:
                car.setRemoteBatteryLow(true);
                break;

            case 18:
                car.setRemoteSignalUnreliable(true);
                break;

            case 19:
                car.showStates();
                break;

            case 20:
                car.showLogs();
                break;

            case 21:
                car.processEvents();
                break;

            case 22:
                car.processAlerts();
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice.\n";
        }

        if (ch != 0)
            pauseScreen();

    } while (ch != 0);
}