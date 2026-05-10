#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>

using namespace std;

class Appointment 
{
    int appointmentId;
    int patientId;
    int doctorId;
    char* date;
    char* timeSlot;
    char* status;

public:
    Appointment();
    Appointment(int aid, int pid, int did, const char* date,
        const char* time, const char* status);
    Appointment(const Appointment& other);
    Appointment& operator=(const Appointment& other);
    ~Appointment();

    int getAppointmentId() const;
    int getId() const;
    int getPatientId() const;
    int getDoctorId() const;
    const char* getDate() const;
    const char* getTimeSlot() const;
    const char* getStatus() const;

    void setStatus(const char* s);

    bool operator==(const Appointment& other) const;  // Conflict check

    void display() const;
    char* toFileString() const;
};

#endif
