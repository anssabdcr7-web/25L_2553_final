#ifndef BILL_H
#define BILL_H

#include <iostream>

using namespace std;

class Bill 
{
    int billId;
    int patientId;
    int appointmentId;
    double amount;
    char* status;   // paid, unpaid, cancelled
    char* date;

public:
    Bill();
    Bill(int bid, int pid, int aid, double amt, const char* status, const char* date);
    Bill(const Bill& other);
    Bill& operator=(const Bill& other);
    ~Bill();

    int getBillId() const;
    int getId() const;
    int getPatientId() const;
    int getAppointmentId() const;
    double getAmount() const;
    const char* getStatus() const;
    const char* getDate() const;

    void setStatus(const char* s);

    char* toFileString() const;
    void display() const;
};

#endif