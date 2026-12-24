#include "hospital.h"

#include <iostream>

namespace
{
bool isSupportedRoomType(const std::string& type)
{
    return type == "Reception" || type == "Diagnosis" || type == "Treatment";
}

void displayRoomSummary(const Room* room)
{
    std::cout << "Room ID: " << room->roomId
              << ", Name: " << room->roomName
              << ", Type: " << room->roomType
              << ", Capacity: " << room->capacity
              << ", Occupancy: " << room->currentCount << '\n';
}

Patient* findPatientInHospital(Hospital H, int patientId, int& foundRoomId)
{
    foundRoomId = -1;
    Room* room = H.firstRoom;
    while (room != nullptr)
    {
        Patient* patient = room->firstPatient;
        while (patient != nullptr)
        {
            if (patient->patientId == patientId)
            {
                foundRoomId = room->roomId;
                return patient;
            }
            patient = patient->next;
        }
        room = room->next;
    }
    return nullptr;
}
}

void initHospital(Hospital& H)
{
    H.firstRoom = nullptr;
}

Room* createRoom(int id, std::string name, std::string type, int capacity)
{
    if (id <= 0 || name.empty() || !isSupportedRoomType(type) || capacity <= 0)
    {
        std::cout << "Invalid room details.\n";
        return nullptr;
    }

    Room* room = new Room;
    room->roomId = id;
    room->roomName = name;
    room->roomType = type;
    room->capacity = capacity;
    room->currentCount = 0;
    room->firstPatient = nullptr;
    room->lastPatient = nullptr;
    room->next = nullptr;
    return room;
}

void addRoom(Hospital& H, Room* r)
{
    if (r == nullptr)
    {
        std::cout << "Cannot add an invalid room.\n";
        return;
    }

    if (findRoomById(H, r->roomId) != nullptr)
    {
        std::cout << "Room ID is already in use.\n";
        delete r;
        return;
    }

    if (H.firstRoom == nullptr)
    {
        H.firstRoom = r;
        return;
    }

    Room* current = H.firstRoom;
    while (current->next != nullptr)
    {
        current = current->next;
    }
    current->next = r;
}

Room* findRoomById(Hospital H, int roomId)
{
    Room* current = H.firstRoom;
    while (current != nullptr)
    {
        if (current->roomId == roomId)
        {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void displayAllRooms(Hospital H)
{
    if (H.firstRoom == nullptr)
    {
        std::cout << "No rooms are registered.\n";
        return;
    }

    Room* current = H.firstRoom;
    while (current != nullptr)
    {
        displayRoomSummary(current);
        current = current->next;
    }
}

Patient* createPatient(int id, std::string name, std::string illness, int patience)
{
    if (id <= 0 || name.empty() || illness.empty() || patience < 0 || patience > 100)
    {
        std::cout << "Invalid patient details.\n";
        return nullptr;
    }

    Patient* patient = new Patient;
    patient->patientId = id;
    patient->name = name;
    patient->illness = illness;
    patient->patience = patience;
    patient->status = "Waiting";
    patient->next = nullptr;
    return patient;
}

bool enqueuePatient(Room* r, Patient* p)
{
    if (r == nullptr || p == nullptr)
    {
        std::cout << "Cannot enqueue a missing room or patient.\n";
        return false;
    }

    if (r->currentCount >= r->capacity)
    {
        std::cout << "Room is full.\n";
        return false;
    }

    p->next = nullptr;
    if (r->firstPatient == nullptr)
    {
        r->firstPatient = p;
        r->lastPatient = p;
    }
    else
    {
        r->lastPatient->next = p;
        r->lastPatient = p;
    }
    r->currentCount++;
    return true;
}

Patient* dequeuePatient(Room* r)
{
    if (r == nullptr || r->firstPatient == nullptr)
    {
        std::cout << "Room queue is empty.\n";
        return nullptr;
    }

    Patient* patient = r->firstPatient;
    r->firstPatient = patient->next;
    if (r->firstPatient == nullptr)
    {
        r->lastPatient = nullptr;
    }
    patient->next = nullptr;
    r->currentCount--;
    return patient;
}

void displayRoomQueue(Room* r)
{
    if (r == nullptr)
    {
        std::cout << "Room was not found.\n";
        return;
    }

    if (r->firstPatient == nullptr)
    {
        std::cout << "No patients waiting.\n";
        return;
    }

    Patient* current = r->firstPatient;
    while (current != nullptr)
    {
        std::cout << "Patient ID: " << current->patientId
                  << ", Name: " << current->name
                  << ", Illness: " << current->illness
                  << ", Patience: " << current->patience
                  << ", Status: " << current->status << '\n';
        current = current->next;
    }
}

void displayHospitalOverview(Hospital H)
{
    if (H.firstRoom == nullptr)
    {
        std::cout << "No rooms are registered.\n";
        return;
    }

    Room* current = H.firstRoom;
    while (current != nullptr)
    {
        displayRoomSummary(current);
        displayRoomQueue(current);
        current = current->next;
    }
}

Room* findShortestQueueRoom(Hospital H, std::string roomType)
{
    Room* best = nullptr;
    Room* current = H.firstRoom;
    while (current != nullptr)
    {
        if (current->roomType == roomType && current->currentCount < current->capacity)
        {
            if (best == nullptr ||
                current->currentCount < best->currentCount ||
                (current->currentCount == best->currentCount && current->roomId < best->roomId))
            {
                best = current;
            }
        }
        current = current->next;
    }

    if (best == nullptr)
    {
        std::cout << "No eligible " << roomType << " room is available.\n";
    }
    return best;
}

bool transferPatient(Hospital& H, int fromRoomId, int toRoomId)
{
    Room* fromRoom = findRoomById(H, fromRoomId);
    Room* toRoom = findRoomById(H, toRoomId);
    if (fromRoom == nullptr || toRoom == nullptr)
    {
        std::cout << "Source or destination room was not found.\n";
        return false;
    }
    if (fromRoom == toRoom)
    {
        std::cout << "Source and destination must be different rooms.\n";
        return false;
    }
    const bool isAllowedTransition =
        (fromRoom->roomType == "Reception" && toRoom->roomType == "Diagnosis") ||
        (fromRoom->roomType == "Diagnosis" && toRoom->roomType == "Treatment");
    if (!isAllowedTransition)
    {
        std::cout << "Transfer not allowed. Patients may move only from Reception to Diagnosis "
                     "or Diagnosis to Treatment.\n";
        return false;
    }
    if (fromRoom->firstPatient == nullptr)
    {
        std::cout << "Source room is empty.\n";
        return false;
    }
    if (toRoom->currentCount >= toRoom->capacity)
    {
        std::cout << "Destination room is full.\n";
        return false;
    }

    Patient* patient = dequeuePatient(fromRoom);
    const std::string previousStatus = patient->status;
    patient->status = toRoom->roomType == "Treatment" ? "Diagnosed" : "Waiting";
    if (!enqueuePatient(toRoom, patient))
    {
        patient->status = previousStatus;
        patient->next = fromRoom->firstPatient;
        fromRoom->firstPatient = patient;
        if (fromRoom->lastPatient == nullptr)
        {
            fromRoom->lastPatient = patient;
        }
        fromRoom->currentCount++;
        std::cout << "Transfer failed; the patient remains in the source room.\n";
        return false;
    }

    std::cout << "Patient transferred successfully.\n";
    return true;
}

bool treatNextPatient(Hospital& H, int roomId)
{
    Room* room = findRoomById(H, roomId);
    if (room == nullptr)
    {
        std::cout << "Treatment room was not found.\n";
        return false;
    }
    if (room->roomType != "Treatment")
    {
        std::cout << "Room is not a Treatment room.\n";
        return false;
    }
    if (room->firstPatient == nullptr)
    {
        std::cout << "Treatment room is empty.\n";
        return false;
    }

    Patient* patient = dequeuePatient(room);
    patient->status = "Treated";
    std::cout << "Treated and discharged: " << patient->name
              << " (ID " << patient->patientId << "), illness: " << patient->illness
              << ", status: " << patient->status << ".\n";
    delete patient;
    return true;
}

void simulatePatienceDecay(Hospital& H, int amount)
{
    if (amount <= 0)
    {
        std::cout << "Patience decay amount must be positive.\n";
        return;
    }

    int processedCount = 0;
    int leftCount = 0;
    Room* room = H.firstRoom;
    while (room != nullptr)
    {
        Patient* previous = nullptr;
        Patient* current = room->firstPatient;
        while (current != nullptr)
        {
            Patient* next = current->next;
            const int previousPatience = current->patience;
            if (previousPatience <= amount)
            {
                current->patience = 0;
                current->status = "Left";
                std::cout << "Patient left with zero patience: " << current->name
                          << " (ID " << current->patientId << "), status: "
                          << current->status << ".\n";

                if (previous == nullptr)
                {
                    room->firstPatient = next;
                }
                else
                {
                    previous->next = next;
                }

                if (room->lastPatient == current)
                {
                    room->lastPatient = previous;
                }
                room->currentCount--;
                delete current;
                leftCount++;
            }
            else
            {
                current->patience = previousPatience - amount;
                std::cout << "Patient ID: " << current->patientId
                          << ", patience: " << previousPatience << " -> "
                          << current->patience << ".\n";
                previous = current;
            }
            processedCount++;
            current = next;
        }
        room = room->next;
    }

    if (processedCount == 0)
    {
        std::cout << "No patients were available for patience decay.\n";
        return;
    }

    std::cout << "Patience decay complete: " << processedCount
              << " patient(s) processed, " << leftCount
              << " patient(s) left.\n";
}

bool patientIdExists(Hospital H, int patientId)
{
    int foundRoomId = -1;
    return findPatientInHospital(H, patientId, foundRoomId) != nullptr;
}

Patient* searchPatientById(Hospital H, int patientId, int& foundRoomId)
{
    Patient* patient = findPatientInHospital(H, patientId, foundRoomId);
    if (patient == nullptr)
    {
        std::cout << "Patient was not found.\n";
    }
    return patient;
}

void clearHospital(Hospital& H)
{
    Room* room = H.firstRoom;
    while (room != nullptr)
    {
        Room* nextRoom = room->next;
        Patient* patient = room->firstPatient;
        while (patient != nullptr)
        {
            Patient* nextPatient = patient->next;
            delete patient;
            patient = nextPatient;
        }
        delete room;
        room = nextRoom;
    }
    H.firstRoom = nullptr;
}
