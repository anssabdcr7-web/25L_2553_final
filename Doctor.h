#ifndef DOCTOR_H
#define DOCTOR_H

#include <iostream>
#include "Person.h"

using namespace std;

class Doctor : public Person 
{
    char* specialization;
    char* contact;
    double fee;

public:
    Doctor();
    Doctor(int id, const char* name, const char* specialization,
        const char* contact, const char* password, double fee);
    Doctor(const Doctor& other);
    Doctor& operator=(const Doctor& other);
    ~Doctor() override;

    void display() const override;
    char* toFileString() const override;

    const char* getSpecialization() const;
    double getFee() const;
    const char* getContact() const;

    bool operator==(const Doctor& other) const;

    friend ostream& operator<<(ostream& out, const Doctor& d);
};

#endif
