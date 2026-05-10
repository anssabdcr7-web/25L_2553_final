#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include "Person.h"

using namespace std;

class Admin : public Person 
{
public:
    Admin();
    Admin(int id, const char* name, const char* password);
    Admin(const Admin& other);
    Admin& operator=(const Admin& other);
    ~Admin() override;

    void display() const override;
    char* toFileString() const override;
};

#endif