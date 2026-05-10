#include "Patient.h"
#include "Utils.h"

Patient::Patient() : Person(), age(0), gender(nullptr), contact(nullptr), balance(0.0) {}

Patient::Patient(int id, const char* name, int age, const char* gender,
    const char* contact, const char* password, double balance)
    : Person(id, name, password), age(age), balance(balance)
{
    this->gender = my_strdup(gender);
    this->contact = my_strdup(contact);
}

Patient::Patient(const Patient& other) : Person(other), age(other.age), balance(other.balance)
{
    this->gender = my_strdup(other.gender);
    this->contact = my_strdup(other.contact);
}

Patient& Patient::operator=(const Patient& other)
{
    if (this != &other)
    {
        Person::operator=(other);
        age = other.age;
        balance = other.balance;
        delete[] gender;
        delete[] contact;
        gender = my_strdup(other.gender);
        contact = my_strdup(other.contact);
    }
    return *this;
}

Patient::~Patient()
{
    delete[] gender;
    delete[] contact;
}

void Patient::display() const
{
    cout << *this;
}

char* Patient::toFileString() const
{
    char* buffer = new char[500];
    buffer[0] = '\0';
    
    char temp[50];
    my_itoa(id, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, name ? name : "");
    my_strconcat(buffer, ",");
    
    my_itoa(age, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, gender ? gender : "");
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, contact ? contact : "");
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, password ? password : "");
    my_strconcat(buffer, ",");
    
    my_ftoa(balance, temp);
    my_strconcat(buffer, temp);
    
    return buffer;
}

double Patient::getBalance() const
{
    return balance;
}

void Patient::setBalance(double b)
{
    balance = b;
}

Patient& Patient::operator+=(double amount)
{
    balance += amount;
    return *this;
}

Patient& Patient::operator-=(double amount)
{
    balance -= amount;
    return *this;
}

bool Patient::operator==(const Patient& other) const
{
    return this->id == other.id;
}

ostream& operator<<(ostream& os, const Patient& p)
{
    os << "Patient ID: " << p.id 
       << ", Name: " << (p.name ? p.name : "N/A") 
       << ", Age: " << p.age 
       << ", Gender: " << (p.gender ? p.gender : "N/A") 
       << ", Contact: " << (p.contact ? p.contact : "N/A") 
       << ", Balance: " << p.balance;
    return os;
}