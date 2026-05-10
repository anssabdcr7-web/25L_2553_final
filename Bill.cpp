#include "Bill.h"
#include "Utils.h"

Bill::Bill() : billId(0), patientId(0), appointmentId(0), amount(0.0), status(nullptr), date(nullptr) {}

Bill::Bill(int bid, int pid, int aid, double amt, const char* status, const char* date)
    : billId(bid), patientId(pid), appointmentId(aid), amount(amt) 
{
    this->status = my_strdup(status);
    this->date = my_strdup(date);
}

Bill::Bill(const Bill& other) 
    : billId(other.billId), patientId(other.patientId), appointmentId(other.appointmentId), amount(other.amount)
{
    this->status = my_strdup(other.status);
    this->date = my_strdup(other.date);
}

Bill& Bill::operator=(const Bill& other)
{
    if (this != &other)
    {
        billId = other.billId;
        patientId = other.patientId;
        appointmentId = other.appointmentId;
        amount = other.amount;
        
        delete[] status;
        delete[] date;
        
        status = my_strdup(other.status);
        date = my_strdup(other.date);
    }
    return *this;
}

Bill::~Bill() 
{
    delete[] status;
    delete[] date;
}

int Bill::getBillId() const { return billId; }
int Bill::getId() const { return billId; }
int Bill::getPatientId() const { return patientId; }
int Bill::getAppointmentId() const { return appointmentId; }
double Bill::getAmount() const { return amount; }
const char* Bill::getStatus() const { return status; }
const char* Bill::getDate() const { return date; }

void Bill::setStatus(const char* s) 
{
    delete[] status;
    status = my_strdup(s);
}

char* Bill::toFileString() const 
{
    char* buffer = new char[500];
    buffer[0] = '\0';
    
    char temp[50];
    my_itoa(billId, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_itoa(patientId, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_itoa(appointmentId, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_ftoa(amount, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, status ? status : "");
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, date ? date : "");
    
    return buffer;
}

void Bill::display() const 
{
    cout << "Bill ID: " << billId 
         << " | Patient ID: " << patientId 
         << " | Apt ID: " << appointmentId 
         << " | Amount: " << amount 
         << " | Status: " << (status ? status : "N/A") 
         << " | Date: " << (date ? date : "N/A") << endl;
}