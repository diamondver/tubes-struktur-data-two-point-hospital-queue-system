#include "hospital.h"

#include <cctype>
#include <iostream>
#include <limits>

using namespace std;

void displayMenu()
{
    cout << "\n=== Two Point Hospital ===\n";
    cout << "1. Add Room\n";
    cout << "2. Register New Patient\n";
    cout << "3. View All Rooms and Patient Queues\n";
    cout << "4. Search Patient by ID\n";
    cout << "5. Transfer Front Patient\n";
    cout << "6. Treat and Discharge Front Patient\n";
    cout << "7. Simulate Patience Decay\n";
    cout << "8. Exit\n";
}

bool readIntegerPrompt(const string& prompt, int& value)
{
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            return true;
        }
        if (cin.eof())
        {
            return false;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a whole number.\n";
    }
}

bool isBlank(const string& value)
{
    for (string::size_type index = 0; index < value.length(); index++)
    {
        if (!isspace(static_cast<unsigned char>(value[index])))
        {
            return false;
        }
    }
    return true;
}

bool readNonBlankLinePrompt(const string& prompt, const string& errorMessage, string& value)
{
    while (true)
    {
        cout << prompt;
        if (!getline(cin, value))
        {
            return false;
        }
        if (isBlank(value))
        {
            cout << errorMessage;
            continue;
        }
        return true;
    }
}

void addRoomAction(Hospital& hospital)
{
    int roomId = 0;
    while (true)
    {
        if (!readIntegerPrompt("Room ID: ", roomId))
        {
            return;
        }
        if (roomId <= 0)
        {
            cout << "Room ID must be positive.\n";
        }
        else if (findRoomById(hospital, roomId) != nullptr)
        {
            cout << "Room ID is already in use.\n";
        }
        else
        {
            break;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string roomName;
    if (!readNonBlankLinePrompt("Room name: ", "Room name cannot be empty.\n", roomName))
    {
        return;
    }

    string roomType;
    while (true)
    {
        cout << "Room type (Reception, Diagnosis, Treatment): ";
        if (!(cin >> roomType))
        {
            return;
        }
        if (roomType == "Reception" || roomType == "Diagnosis" || roomType == "Treatment")
        {
            break;
        }
        cout << "Unsupported room type. Choose Reception, Diagnosis, or Treatment.\n";
    }

    int capacity = 0;
    while (true)
    {
        if (!readIntegerPrompt("Room capacity: ", capacity))
        {
            return;
        }
        if (capacity <= 0)
        {
            cout << "Room capacity must be positive.\n";
        }
        else
        {
            break;
        }
    }

    Room* room = createRoom(roomId, roomName, roomType, capacity);
    if (room == nullptr)
    {
        cout << "Room could not be created.\n";
        return;
    }
    addRoom(hospital, room);
    cout << "Room added successfully.\n";
}

void registerPatientAction(Hospital& hospital)
{
    int patientId = 0;
    while (true)
    {
        if (!readIntegerPrompt("Patient ID: ", patientId))
        {
            return;
        }
        if (patientId <= 0)
        {
            cout << "Patient ID must be positive.\n";
        }
        else if (patientIdExists(hospital, patientId))
        {
            cout << "Patient ID is already in use.\n";
        }
        else
        {
            break;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string patientName;
    if (!readNonBlankLinePrompt("Patient name: ", "Patient name cannot be empty.\n", patientName))
    {
        return;
    }

    string illness;
    if (!readNonBlankLinePrompt("Illness: ", "Illness cannot be empty.\n", illness))
    {
        return;
    }

    int patience = 0;
    while (true)
    {
        if (!readIntegerPrompt("Patience (0-100): ", patience))
        {
            return;
        }
        if (patience < 0 || patience > 100)
        {
            cout << "Patience must be between 0 and 100.\n";
        }
        else
        {
            break;
        }
    }

    Room* room = findShortestQueueRoom(hospital, "Reception");
    if (room == nullptr)
    {
        return;
    }

    Patient* patient = createPatient(patientId, patientName, illness, patience);
    if (patient == nullptr)
    {
        return;
    }
    if (!enqueuePatient(room, patient))
    {
        delete patient;
        cout << "Patient registration failed because the room is full.\n";
        return;
    }

    cout << "Patient registered successfully.\n"
         << "Assigned to: " << room->roomName << " (#" << room->roomId << ") - "
         << room->currentCount << "/" << room->capacity << " patients.\n";
}

void viewRoomsAction(Hospital& hospital)
{
    displayHospitalOverview(hospital);
}

void searchPatientAction(Hospital& hospital)
{
    int patientId = 0;
    while (true)
    {
        if (!readIntegerPrompt("Patient ID: ", patientId))
        {
            return;
        }
        if (patientId <= 0)
        {
            cout << "Patient ID must be positive.\n";
        }
        else
        {
            break;
        }
    }

    int foundRoomId = -1;
    Patient* patient = searchPatientById(hospital, patientId, foundRoomId);
    if (patient == nullptr)
    {
        return;
    }

    Room* room = findRoomById(hospital, foundRoomId);
    if (room == nullptr)
    {
        cout << "The patient's room could not be found.\n";
        return;
    }

    cout << "\nPatient found:\n"
         << "Patient ID: " << patient->patientId << '\n'
         << "Name: " << patient->name << '\n'
         << "Illness: " << patient->illness << '\n'
         << "Patience: " << patient->patience << '\n'
         << "Status: " << patient->status << '\n'
         << "Room: " << room->roomName << " (#" << room->roomId << ")\n";
}

void transferPatientAction(Hospital& hospital)
{
    int fromRoomId = 0;
    while (true)
    {
        if (!readIntegerPrompt("Source room ID: ", fromRoomId))
        {
            return;
        }
        if (fromRoomId <= 0)
        {
            cout << "Room ID must be positive.\n";
        }
        else
        {
            break;
        }
    }

    int toRoomId = 0;
    while (true)
    {
        if (!readIntegerPrompt("Destination room ID: ", toRoomId))
        {
            return;
        }
        if (toRoomId <= 0)
        {
            cout << "Room ID must be positive.\n";
        }
        else
        {
            break;
        }
    }

    Room* fromRoom = findRoomById(hospital, fromRoomId);
    Room* toRoom = findRoomById(hospital, toRoomId);
    Patient* patient = fromRoom == nullptr ? nullptr : fromRoom->firstPatient;
    const int fromCountBefore = fromRoom == nullptr ? 0 : fromRoom->currentCount;
    const int toCountBefore = toRoom == nullptr ? 0 : toRoom->currentCount;

    if (!transferPatient(hospital, fromRoomId, toRoomId))
    {
        return;
    }

    cout << "Patient: " << patient->name << " (#" << patient->patientId << ")\n"
         << "Status: " << patient->status << '\n'
         << "From: " << fromRoom->roomName << " (#" << fromRoom->roomId << "), occupancy "
         << fromCountBefore << "/" << fromRoom->capacity << " -> "
         << fromRoom->currentCount << "/" << fromRoom->capacity << '\n'
         << "To: " << toRoom->roomName << " (#" << toRoom->roomId << "), occupancy "
         << toCountBefore << "/" << toRoom->capacity << " -> "
         << toRoom->currentCount << "/" << toRoom->capacity << '\n';
}

void treatPatientAction(Hospital& hospital)
{
    int roomId = 0;
    while (true)
    {
        if (!readIntegerPrompt("Treatment room ID: ", roomId))
        {
            return;
        }
        if (roomId <= 0)
        {
            cout << "Room ID must be positive.\n";
        }
        else
        {
            break;
        }
    }

    treatNextPatient(hospital, roomId);
}

void simulatePatienceDecayAction(Hospital& hospital)
{
    int amount = 0;
    while (true)
    {
        if (!readIntegerPrompt("Patience decrement amount: ", amount))
        {
            return;
        }
        if (amount <= 0)
        {
            cout << "Patience decrement amount must be positive.\n";
        }
        else
        {
            break;
        }
    }

    simulatePatienceDecay(hospital, amount);
}

void runMenu(Hospital& hospital)
{
    bool running = true;
    int choice = 0;

    while (running)
    {
        displayMenu();
        cout << "Choose an option: ";
        if (!(cin >> choice))
        {
            if (cin.eof())
            {
                cout << "\nInput closed. Exiting.\n";
                break;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Enter a number from 1 to 8.\n";
            continue;
        }

        if (choice < 1 || choice > 8)
        {
            cout << "Invalid choice. Enter a number from 1 to 8.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            addRoomAction(hospital);
            break;
        case 2:
            registerPatientAction(hospital);
            break;
        case 3:
            viewRoomsAction(hospital);
            break;
        case 4:
            searchPatientAction(hospital);
            break;
        case 5:
            transferPatientAction(hospital);
            break;
        case 6:
            treatPatientAction(hospital);
            break;
        case 7:
            simulatePatienceDecayAction(hospital);
            break;
        case 8:
            running = false;
            break;
        }
    }
}

int main()
{
    Hospital hospital;
    initHospital(hospital);
    addRoom(hospital, createRoom(1, "GP's Office", "Diagnosis", 5));
    addRoom(hospital, createRoom(2, "X-Ray Room", "Diagnosis", 4));
    addRoom(hospital, createRoom(3, "Pharmacy", "Treatment", 5));
    addRoom(hospital, createRoom(4, "Reception Desk", "Reception", 5));

    runMenu(hospital);
    clearHospital(hospital);
    return 0;
}
