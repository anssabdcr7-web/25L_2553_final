#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include "Utils.h"

class Person 
{
protected:
    int id;
    char* name;
    char* password;

public:
    Person();
    Person(int id, const char* name, const char* password);
    Person(const Person& other); // Copy constructor
    Person& operator=(const Person& other); // Assignment operator
    virtual ~Person();

    int getId() const;
    const char* getName() const;
    bool checkPassword(const char* input) const;

    virtual void display() const = 0;
    virtual char* toFileString() const = 0;
};

#endif