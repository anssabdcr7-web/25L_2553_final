#include "Admin.h"
#include "Utils.h"

Admin::Admin() : Person() {}

Admin::Admin(int id, const char* name, const char* password)
    : Person(id, name, password) {}

Admin::Admin(const Admin& other) : Person(other) {}

Admin& Admin::operator=(const Admin& other)
{
    if (this != &other)
    {
        Person::operator=(other);
    }
    return *this;
}

Admin::~Admin() {}

void Admin::display() const
{
    cout << "Admin ID: " << id << ", Name: " << (name ? name : "N/A") << endl;
}

char* Admin::toFileString() const
{
    char* buffer = new char[500];
    buffer[0] = '\0';
    
    char temp[50];
    my_itoa(id, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, name ? name : "");
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, password ? password : "");
    
    return buffer;
}