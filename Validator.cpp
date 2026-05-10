#define _CRT_SECURE_NO_WARNINGS
#include "Validator.h"
#include "Utils.h"
#include <ctime>

bool Validator::isValidDate(const char* date) 
{
    if (!date) return false;
    // format DD-MM-YYYY
    if (my_strlen(date) != 10) return false;
    
    if (*(date + 2) != '-' || *(date + 5) != '-') return false;
    
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (*(date + i) < '0' || *(date + i) > '9') return false;
    }
    
    char temp[5];
    
    temp[0] = *(date + 0); temp[1] = *(date + 1); temp[2] = '\0';
    int day = my_atoi(temp);
    
    temp[0] = *(date + 3); temp[1] = *(date + 4); temp[2] = '\0';
    int month = my_atoi(temp);
    
    temp[0] = *(date + 6); temp[1] = *(date + 7); temp[2] = *(date + 8); temp[3] = *(date + 9); temp[4] = '\0';
    int year = my_atoi(temp);
    
    if (day < 1 || day > 31) return false;
    if (month < 1 || month > 12) return false;
    
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    int currentYear = now->tm_year + 1900;
    
    if (year < currentYear) return false;
    
    return true;
}

bool Validator::isValidTimeSlot(const char* time) 
{
    if (!time) return false;
    const char* slots[] = {
        "09:00", "10:00", "11:00", "12:00", 
        "13:00", "14:00", "15:00", "16:00"
    };
    
    for (int i = 0; i < 8; i++) {
        if (my_strcmp(time, *(slots + i)) == 0) {
            return true;
        }
    }
    return false;
}

bool Validator::isValidContact(const char* contact) 
{
    if (!contact) return false;
    if (my_strlen(contact) != 11) return false;
    
    for (int i = 0; i < 11; i++) {
        if (*(contact + i) < '0' || *(contact + i) > '9') return false;
    }
    return true;
}

bool Validator::isValidPassword(const char* pass) 
{
    if (!pass) return false;
    if (my_strlen(pass) < 6) return false;
    return true;
}

bool Validator::isPositiveDouble(const char* str, double& value) 
{
    if (!str) return false;
    value = my_atof(str);
    return value >= 0.0;
}

bool Validator::isPositiveInt(const char* str, int& value) 
{
    if (!str) return false;
    value = my_atoi(str);
    return value >= 0;
}