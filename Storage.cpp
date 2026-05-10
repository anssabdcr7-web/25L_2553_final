#include "Storage.h"
#include <iostream>

using namespace std;

template <class T>
Storage<T>::Storage() : count(0) {}

template <class T>
bool Storage<T>::add(const T& item) 
{
    if (count >= 100) return false;
    *(data + count) = item;
    count++;
    return true;
}

template <class T>
bool Storage<T>::remove(int id) 
{
    for (int i = 0; i < count; i++) 
    {
        if ((*(data + i)).getId() == id) 
        {
            for (int j = i; j < count - 1; j++) {
                *(data + j) = *(data + j + 1);
            }
            count--;
            return true;
        }
    }
    return false;
}

template <class T>
T* Storage<T>::find(int id) 
{
    for (int i = 0; i < count; i++) 
    {
        if ((*(data + i)).getId() == id) 
        {
            return (data + i);
        }
    }
    return nullptr;
}

template <class T>
T* Storage<T>::getAll() 
{
    return data;
}

template <class T>
int Storage<T>::size() const 
{
    return count;
}

template <class T>
void Storage<T>::clear() 
{
    count = 0;
}

#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"

template class Storage<Patient>;
template class Storage<Doctor>;
template class Storage<Admin>;
template class Storage<Appointment>;
template class Storage<Bill>;
template class Storage<Prescription>;