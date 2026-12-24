#ifndef HOSPITAL_H_INCLUDED
#define HOSPITAL_H_INCLUDED

#include <string>

struct Patient
{
    int patientId;
    std::string name;
    std::string illness;
    int patience;
    std::string status;
    Patient* next;
};

struct Room
{
    int roomId;
    std::string roomName;
    std::string roomType;
    int capacity;
    int currentCount;
    Patient* firstPatient;
    Patient* lastPatient;
    Room* next;
};

struct Hospital
{
    Room* firstRoom;
};

void initHospital(Hospital& H);
Room* createRoom(int id, std::string name, std::string type, int capacity);
void addRoom(Hospital& H, Room* r);
Room* findRoomById(Hospital H, int roomId);

Patient* createPatient(int id, std::string name, std::string illness, int patience);
bool enqueuePatient(Room* r, Patient* p);
Patient* dequeuePatient(Room* r);

void displayAllRooms(Hospital H);
void displayRoomQueue(Room* r);
void displayHospitalOverview(Hospital H);

Room* findShortestQueueRoom(Hospital H, std::string roomType);
bool transferPatient(Hospital& H, int fromRoomId, int toRoomId);
bool treatNextPatient(Hospital& H, int roomId);
void simulatePatienceDecay(Hospital& H, int amount);
bool patientIdExists(Hospital H, int patientId);
Patient* searchPatientById(Hospital H, int patientId, int& foundRoomId);

void clearHospital(Hospital& H);


#endif // HOSPITAL_H_INCLUDED
