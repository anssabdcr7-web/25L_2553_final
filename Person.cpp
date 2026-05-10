#include "Person.h"

Person::Person() : id(0), name(nullptr), password(nullptr) {}

Person::Person(int id, const char* name, const char* password) : id(id) 
{
    this->name = my_strdup(name);
    this->password = my_strdup(password);
}

Person::Person(const Person& other) : id(other.id) 
{
    this->name = my_strdup(other.name);
    this->password = my_strdup(other.password);
}

Person& Person::operator=(const Person& other) 
{
    if (this != &other) 
    {
        id = other.id;
        delete[] name;
        delete[] password;
        name = my_strdup(other.name);
        password = my_strdup(other.password);
    }
    return *this;
}

Person::~Person() 
{
    delete[] name;
    delete[] password;
}

int Person::getId() const 
{
    return id;
}

const char* Person::getName() const 
{
    return name;
}

bool Person::checkPassword(const char* input) const 
{
    if (!password || !input) return false;
    return my_strcmp(password, input) == 0;
}