////////// Prescription.h (updated) //////////
#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

#include <iostream>

using namespace std;

class Prescription
{
    int prescriptionId;
    int appointmentId;
    int patientId;
    int doctorId;
    char* date;
    char* medicines;
    char* notes;

public:
    Prescription();
    Prescription(int pid, int aid, int patid, int did, const char* date,
        const char* meds, const char* notes);
    Prescription(const Prescription& other);
    Prescription& operator=(const Prescription& other);
    ~Prescription();

    int getId() const;
    int getAppointmentId() const;
    int getPatientId() const;
    int getDoctorId() const;
    const char* getDate() const;
    const char* getMedicines() const;
    const char* getNotes() const;

    char* toFileString() const;
    void display() const;
};

#endif