#include <iostream>
#include <string>
using namespace std;

// ================= DEVICE CLASS =================
class Device {
private:
    string name;
    bool isOn;
    int brightness;

public:
    // Default constructor
    Device() {
        name = "Unknown";
        isOn = false;
        brightness = 50;
    }

    // Parameterized constructor
    Device(string n, bool status, int b) {
        name = n;
        isOn = status;
        brightness = (b >= 0 && b <= 100) ? b : 50;
    }

    // Destructor
    ~Device() {
        cout << "Device " << name << " is being removed." << endl;
    }

    // Setters & Getters
    void setName(string n) { name = n; }
    string getName() const { return name; }

    void setBrightness(int b) {
        if (b >= 0 && b <= 100)
            brightness = b;
        else
            cout << "Brightness must be between 0 and 100." << endl;
    }

    int getBrightness() const { return brightness; }

    void turnOn() { isOn = true; }
    void turnOff() { isOn = false; }
    bool getStatus() const { return isOn; }

    // Display
    void showInfo() const {
        cout << "Name: " << name
            << ", Status: " << (isOn ? "ON" : "OFF")
            << ", Brightness: " << brightness << endl;
    }
};

// ================= ROOM CLASS =================
class Room {
private:
    string roomName;
    Device devices[5];
    int count;

public:
    // Constructor
    Room(string name) {
        roomName = name;
        count = 0;
    }

    // Destructor
    ~Room() {
        cout << "Room " << roomName << " manager closed." << endl;
    }

    void addDevice(Device d) {
        if (count < 5) {
            devices[count] = d;
            count++;
            cout << "Device added successfully." << endl;
        }
        else {
            cout << "Room is full." << endl;
        }
    }

    void showAllDevices() const {
        if (count == 0) {
            cout << "No devices in room." << endl;
            return;
        }
        for (int i = 0; i < count; i++)
            devices[i].showInfo();
    }

    int findDevice(string name) {
        for (int i = 0; i < count; i++) {
            if (devices[i].getName() == name)
                return i;
        }
        return -1;
    }

    // Toggle device (ASKS USER)
    void toggleDevice(string name) {
        int index = findDevice(name);
        if (index == -1) {
            cout << "Device not found." << endl;
            return;
        }

        int choice;
        cout << "Enter 1 to turn ON, 0 to turn OFF: ";
        cin >> choice;
        cin.ignore(1000, '\n');

        if (choice == 1)
            devices[index].turnOn();
        else
            devices[index].turnOff();

        cout << "Toggle successful. Current Status: "
            << (devices[index].getStatus() ? "ON" : "OFF") << endl;
    }

    void setDeviceBrightness(string name, int b) {
        int index = findDevice(name);
        if (index == -1) {
            cout << "Device not found." << endl;
            return;
        }

        devices[index].setBrightness(b);

        cout << "Brightness changed successfully." << endl;
        cout << "New Brightness: "
            << devices[index].getBrightness() << endl;
    }
};

// ================= MAIN =================
int main() {
    Room room("Bedroom");
    int choice;

    do {
        cout << "\n=== Smart Room Manager ===\n";
        cout << "1. Add Device\n";
        cout << "2. Show All Devices\n";
        cout << "3. Turn Device ON/OFF\n";
        cout << "4. Change Brightness\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(1000, '\n');

        if (choice == 1) {
            string name;
            int status, brightness;

            cout << "Enter device name: ";
            getline(cin, name);

            cout << "Enter status (1 ON / 0 OFF): ";
            cin >> status;

            cout << "Enter brightness: ";
            cin >> brightness;
            cin.ignore(1000, '\n');

            room.addDevice(Device(name, status, brightness));
        }
        else if (choice == 2) {
            room.showAllDevices();
        }
        else if (choice == 3) {
            string name;
            cout << "Enter device name: ";
            getline(cin, name);
            room.toggleDevice(name);
        }
        else if (choice == 4) {
            string name;
            int b;
            cout << "Enter device name: ";
            getline(cin, name);
            cout << "Enter brightness: ";
            cin >> b;
            cin.ignore(1000, '\n');
            room.setDeviceBrightness(name, b);
        }

    } while (choice != 5);

    cout << "Exiting program..." << endl;
    return 0;
}