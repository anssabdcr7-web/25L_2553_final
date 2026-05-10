#include "Doctor.h"
#include "Utils.h"

Doctor::Doctor() : Person(), specialization(nullptr), contact(nullptr), fee(0.0) {}

Doctor::Doctor(int id, const char* name, const char* specialization,
    const char* contact, const char* password, double fee)
    : Person(id, name, password), fee(fee)
{
    this->specialization = my_strdup(specialization);
    this->contact = my_strdup(contact);
}

Doctor::Doctor(const Doctor& other) : Person(other), fee(other.fee)
{
    this->specialization = my_strdup(other.specialization);
    this->contact = my_strdup(other.contact);
}

Doctor& Doctor::operator=(const Doctor& other)
{
    if (this != &other)
    {
        Person::operator=(other);
        fee = other.fee;
        delete[] specialization;
        delete[] contact;
        specialization = my_strdup(other.specialization);
        contact = my_strdup(other.contact);
    }
    return *this;
}

Doctor::~Doctor()
{
    delete[] specialization;
    delete[] contact;
}

void Doctor::display() const
{
    cout << *this;
}

char* Doctor::toFileString() const
{
    char* buffer = new char[500];
    buffer[0] = '\0';
    
    char temp[50];
    my_itoa(id, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, name ? name : "");
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, specialization ? specialization : "");
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, contact ? contact : "");
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, password ? password : "");
    my_strconcat(buffer, ",");
    
    my_ftoa(fee, temp);
    my_strconcat(buffer, temp);
    
    return buffer;
}

const char* Doctor::getSpecialization() const
{
    return specialization;
}

double Doctor::getFee() const
{
    return fee;
}

const char* Doctor::getContact() const
{
    return contact;
}

bool Doctor::operator==(const Doctor& other) const
{
    return this->id == other.id;
}

ostream& operator<<(ostream& out, const Doctor& d)
{
    out << "Doctor ID: " << d.id 
        << ", Name: " << (d.name ? d.name : "N/A") 
        << ", Specialization: " << (d.specialization ? d.specialization : "N/A") 
        << ", Contact: " << (d.contact ? d.contact : "N/A") 
        << ", Fee: " << d.fee;
    return out;
}