////////// main.cpp (updated for SFML) //////////
#include "FileHandler.h"
#include "HospitalException.h"
#include "SFMLUI.h"
#include <iostream>

using namespace std;

Storage<Patient> patients;
Storage<Doctor> doctors;
Storage<Admin> admins;
Storage<Appointment> appointments;
Storage<Bill> bills;
Storage<Prescription> prescriptions;

void loadAllData()
{
    FileHandler::loadPatients(patients);
    FileHandler::loadDoctors(doctors);
    FileHandler::loadAdmins(admins);
    FileHandler::loadAppointments(appointments);
    FileHandler::loadBills(bills);
    FileHandler::loadPrescriptions(prescriptions);
}

int main()
{
    try
    {
        loadAllData();

        // Launch SFML GUI instead of console UI
        SFMLUI ui(patients, doctors, admins, appointments, bills, prescriptions);
        ui.run();
    }
    catch (const HospitalException& e)
    {
        cout << "Critical Error: " << e.what() << endl;
    }
    return 0;
}