#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"

class FileHandler 
{
public:
    static void loadPatients(Storage<Patient>& storage);
    static void loadDoctors(Storage<Doctor>& storage);
    static void loadAdmins(Storage<Admin>& storage);
    static void loadAppointments(Storage<Appointment>& storage);
    static void loadBills(Storage<Bill>& storage);
    static void loadPrescriptions(Storage<Prescription>& storage);

    static void appendPatient(const Patient& p);
    static void appendDoctor(const Doctor& d);
    static void appendAppointment(const Appointment& a);
    static void appendBill(const Bill& b);
    static void appendPrescription(const Prescription& p);

    static void updatePatient(const Patient& p);
    static void updateAppointment(const Appointment& a);
    static void updateBill(const Bill& b);

    static void deleteById(const char* filename, int id);
    static void logSecurity(const char* role, const char* enteredId, const char* result);
    
    static void dischargePatient(int patientId, Storage<Patient>& patients, Storage<Appointment>& appointments, 
                                 Storage<Bill>& bills, Storage<Prescription>& prescriptions);
};

#endif