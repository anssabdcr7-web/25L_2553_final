#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <iostream>

using namespace std;

class Validator 
{
public:
    static bool isValidDate(const char* date);
    static bool isValidTimeSlot(const char* time);
    static bool isValidContact(const char* contact);
    static bool isValidPassword(const char* pass);
    static bool isPositiveDouble(const char* str, double& value);
    static bool isPositiveInt(const char* str, int& value);
};

#endif
