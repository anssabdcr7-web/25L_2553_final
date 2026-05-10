#include "HospitalException.h"
#include "Utils.h"

HospitalException::HospitalException(const char* msg) 
{
    my_strcpy(message, msg);
}

const char* HospitalException::what() const 
{
    return message;
}

FileNotFoundException::FileNotFoundException(const char* msg) : HospitalException(msg) {}

InsufficientFundsException::InsufficientFundsException(const char* msg) : HospitalException(msg) {}

InvalidInputException::InvalidInputException(const char* msg) : HospitalException(msg) {}

SlotUnavailableException::SlotUnavailableException(const char* msg) : HospitalException(msg) {}