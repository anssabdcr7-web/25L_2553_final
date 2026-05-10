#ifndef UI_H
#define UI_H

#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"

class UI 
{
public:
    static void mainMenu(Storage<Patient>& patients, Storage<Doctor>& doctors, Storage<Admin>& admins,
                         Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
                         
    static void patientMenu(Patient& patient, Storage<Patient>& patients, Storage<Doctor>& doctors,
                            Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
                            
    static void doctorMenu(Doctor& doctor, Storage<Patient>& patients, Storage<Doctor>& doctors,
                           Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
                           
    static void adminMenu(Storage<Patient>& patients, Storage<Doctor>& doctors, Storage<Admin>& admins,
                          Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
                          
    static void sortAppointmentsByDate(Appointment* arr, int size);
    static void sortPrescriptionsByDateDesc(Prescription* arr, int size);
    static bool compareDates(const char* date1, const char* date2); // true if date1 < date2
};

#endif
