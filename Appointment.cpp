#include "Appointment.h"
#include "Utils.h"

Appointment::Appointment() 
    : appointmentId(0), patientId(0), doctorId(0), date(nullptr), timeSlot(nullptr), status(nullptr) {}

Appointment::Appointment(int aid, int pid, int did, const char* date,
    const char* time, const char* status)
    : appointmentId(aid), patientId(pid), doctorId(did) 
{
    this->date = my_strdup(date);
    this->timeSlot = my_strdup(time);
    this->status = my_strdup(status);
}

Appointment::Appointment(const Appointment& other) 
    : appointmentId(other.appointmentId), patientId(other.patientId), doctorId(other.doctorId)
{
    this->date = my_strdup(other.date);
    this->timeSlot = my_strdup(other.timeSlot);
    this->status = my_strdup(other.status);
}

Appointment& Appointment::operator=(const Appointment& other)
{
    if (this != &other)
    {
        appointmentId = other.appointmentId;
        patientId = other.patientId;
        doctorId = other.doctorId;
        
        delete[] date;
        delete[] timeSlot;
        delete[] status;
        
        date = my_strdup(other.date);
        timeSlot = my_strdup(other.timeSlot);
        status = my_strdup(other.status);
    }
    return *this;
}

Appointment::~Appointment() 
{
    delete[] date;
    delete[] timeSlot;
    delete[] status;
}

int Appointment::getAppointmentId() const { return appointmentId; }
int Appointment::getId() const { return appointmentId; }
int Appointment::getPatientId() const { return patientId; }
int Appointment::getDoctorId() const { return doctorId; }
const char* Appointment::getDate() const { return date; }
const char* Appointment::getTimeSlot() const { return timeSlot; }
const char* Appointment::getStatus() const { return status; }

void Appointment::setStatus(const char* s) 
{
    delete[] status;
    status = my_strdup(s);
}

bool Appointment::operator==(const Appointment& other) const 
{
    // Conflict check: same doctor, same date, same time slot, neither cancelled
    if (this->doctorId == other.doctorId &&
        my_strcmp(this->date, other.date) == 0 &&
        my_strcmp(this->timeSlot, other.timeSlot) == 0 &&
        my_strcmp(this->status, "cancelled") != 0 &&
        my_strcmp(other.status, "cancelled") != 0) 
    {
        return true;
    }
    return false;
}

void Appointment::display() const 
{
    cout << "Apt ID: " << appointmentId 
         << " | Patient ID: " << patientId 
         << " | Doctor ID: " << doctorId 
         << " | Date: " << (date ? date : "N/A")
         << " | Time: " << (timeSlot ? timeSlot : "N/A") 
         << " | Status: " << (status ? status : "N/A") << endl;
}

char* Appointment::toFileString() const 
{
    char* buffer = new char[500];
    buffer[0] = '\0';
    
    char temp[50];
    my_itoa(appointmentId, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_itoa(patientId, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_itoa(doctorId, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, date ? date : "");
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, timeSlot ? timeSlot : "");
    my_strconcat(buffer, ",");
    
    my_strconcat(buffer, status ? status : "");
    
    return buffer;
}