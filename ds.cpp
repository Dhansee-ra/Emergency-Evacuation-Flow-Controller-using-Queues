#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <windows.h>   

using namespace std;

class Person {
public:
    int id;
    string name;
    string category;

    Person(int i, string n, string c) {
        id = i;
        name = n;
        category = c;
    }
};

class ExitGate {
private:
    int gateNumber;
    queue<Person> normalQueue;
    queue<Person> priorityQueue;

public:
    ExitGate(int number) {
        gateNumber = number;
    }

    void addPerson(Person p) {
        if (p.category == "Injured" ||
            p.category == "Elderly" ||
            p.category == "Child") {
            priorityQueue.push(p);
        } else {
            normalQueue.push(p);
        }

        cout << "Person added to Gate " << gateNumber << endl;
    }

    void evacuateOne() {
        if (!priorityQueue.empty()) {
            Person p = priorityQueue.front();
            priorityQueue.pop();
            cout << "Gate " << gateNumber << " -> Priority Exit: "
                 << p.name << " (" << p.category << ") evacuated.\n";
        }
        else if (!normalQueue.empty()) {
            Person p = normalQueue.front();
            normalQueue.pop();
            cout << "Gate " << gateNumber << " -> Normal Exit: "
                 << p.name << " evacuated.\n";
        }
        else {
            cout << "Gate " << gateNumber << " is empty.\n";
        }
    }

    bool isEmpty() {
        return priorityQueue.empty() && normalQueue.empty();
    }

    void displayStatus() {
        cout << "\nGate " << gateNumber << " Status:\n";
        cout << "Priority Count: " << priorityQueue.size() << endl;
        cout << "Normal Count: " << normalQueue.size() << endl;
    }
};

int main() {
    int numberOfGates;
    cout << "Enter number of Exit Gates: ";
    cin >> numberOfGates;

    vector<ExitGate> gates;
    for (int i = 1; i <= numberOfGates; i++) {
        gates.push_back(ExitGate(i));
    }

    int choice;
    int personID = 1;

    do {
        cout << "\n===== Emergency Evacuation Control System =====\n";
        cout << "1. Add Person\n";
        cout << "2. Evacuate One From Each Gate\n";
        cout << "3. Display Gate Status\n";
        cout << "4. Start Full Evacuation\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            string name, category;
            int gateChoice;

            cout << "Enter Name: ";
            cin >> name;

            cout << "Enter Category (Normal/Elderly/Injured/Child): ";
            cin >> category;

            cout << "Select Gate (1 to " << numberOfGates << "): ";
            cin >> gateChoice;

            if (gateChoice >= 1 && gateChoice <= numberOfGates) {
                Person p(personID++, name, category);
                gates[gateChoice - 1].addPerson(p);
            } else {
                cout << "Invalid Gate Number!\n";
            }
            break;
        }

        case 2:
            for (int i = 0; i < numberOfGates; i++) {
                gates[i].evacuateOne();
            }
            break;

        case 3:
            for (int i = 0; i < numberOfGates; i++) {
                gates[i].displayStatus();
            }
            break;

        case 4:
            cout << "\n?? Starting Full Evacuation...\n";
            bool allEmpty;
            do {
                allEmpty = true;
                for (int i = 0; i < numberOfGates; i++) {
                    if (!gates[i].isEmpty()) {
                        gates[i].evacuateOne();
                        allEmpty = false;
                    }
                }
                Sleep(1000);   
            } while (!allEmpty);

            cout << "\n? All Gates Cleared. Evacuation Completed.\n";
            break;

        case 0:
            cout << "System Shutting Down...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 0);

    return 0;
}
