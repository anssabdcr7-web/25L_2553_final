#ifndef STORAGE_H
#define STORAGE_H
#include <iostream>

using namespace std;

template <class T>
class Storage {
private:
    T data[100];
    int count;

public:
    Storage();
    bool add(const T& item);
    bool remove(int id);
    T* find(int id);
    T* getAll();
    int size() const;
    void clear();
};

#endif
