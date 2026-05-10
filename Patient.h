#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
#include "Person.h"

using namespace std;

class Patient : public Person
{
    int age;
    char* gender;
    char* contact;
    double balance;

public:
    Patient();
    Patient(int id, const char* name, int age, const char* gender,
        const char* contact, const char* password, double balance);
    Patient(const Patient& other);
    Patient& operator=(const Patient& other);
    ~Patient() override;

    void display() const override;
    char* toFileString() const override;

    double getBalance() const;
    void setBalance(double b);

    Patient& operator+=(double amount);
    Patient& operator-=(double amount);
    bool operator==(const Patient& other) const;

    friend ostream& operator<<(ostream& os, const Patient& p);
};

#endif
