#define _CRT_SECURE_NO_WARNINGS
#include "UI.h"
#include "Utils.h"
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"
#include <iostream>
#include <ctime>

using namespace std;

bool UI::compareDates(const char* date1, const char* date2) {
    if (!date1 || !date2) return false;
    char temp[5];
    
    // YYYY
    temp[0] = *(date1 + 6); temp[1] = *(date1 + 7); temp[2] = *(date1 + 8); temp[3] = *(date1 + 9); temp[4] = '\0';
    int y1 = my_atoi(temp);
    temp[0] = *(date2 + 6); temp[1] = *(date2 + 7); temp[2] = *(date2 + 8); temp[3] = *(date2 + 9); temp[4] = '\0';
    int y2 = my_atoi(temp);
    
    if (y1 != y2) return y1 < y2;
    
    // MM
    temp[0] = *(date1 + 3); temp[1] = *(date1 + 4); temp[2] = '\0';
    int m1 = my_atoi(temp);
    temp[0] = *(date2 + 3); temp[1] = *(date2 + 4); temp[2] = '\0';
    int m2 = my_atoi(temp);
    
    if (m1 != m2) return m1 < m2;
    
    // DD
    temp[0] = *(date1 + 0); temp[1] = *(date1 + 1); temp[2] = '\0';
    int d1 = my_atoi(temp);
    temp[0] = *(date2 + 0); temp[1] = *(date2 + 1); temp[2] = '\0';
    int d2 = my_atoi(temp);
    
    return d1 < d2;
}

void UI::sortAppointmentsByDate(Appointment* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (compareDates((*(arr + j + 1)).getDate(), (*(arr + j)).getDate())) {
                Appointment temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                *(arr + j + 1) = temp;
            }
        }
    }
}

// Helper to get patient name
static const char* getPatientName(int id, Storage<Patient>& patients) {
    Patient* p = patients.find(id);
    if (p) return p->getName();
    return "Unknown";
}

// Helper to get doctor name
static const char* getDoctorName(int id, Storage<Doctor>& doctors) {
    Doctor* d = doctors.find(id);
    if (d) return d->getName();
    return "Unknown";
}

void UI::sortPrescriptionsByDateDesc(Prescription* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            // descending order
            if (compareDates((*(arr + j)).getDate(), (*(arr + j + 1)).getDate())) {
                Prescription temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                *(arr + j + 1) = temp;
            }
        }
    }
}

void UI::mainMenu(Storage<Patient>& patients, Storage<Doctor>& doctors, Storage<Admin>& admins,
                  Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions)
{
    char choiceStr[50];
    int choice = 0;
    int attempts = 0;
    char idStr[100];
    char pass[100];

    while (true) {
        cout << "\n1. Patient\n2. Doctor\n3. Admin\n4. Exit\nChoice: ";
        cin.getline(choiceStr, 50);
        choice = my_atoi(choiceStr);

        if (choice == 4) return;

        cout << "ID: "; 
        cin.getline(idStr, 100);
        cout << "Password: "; 
        cin.getline(pass, 100);

        bool loggedIn = false;

        if (choice == 1) {
            for (int i = 0; i < patients.size(); i++) {
                Patient* p = (patients.getAll() + i);
                char pidStr[50];
                my_itoa(p->getId(), pidStr);
                if (my_strcmp(pidStr, idStr) == 0 && p->checkPassword(pass)) {
                    patientMenu(*p, patients, doctors, appointments, bills, prescriptions);
                    loggedIn = true;
                    break;
                }
            }
        }
        else if (choice == 2) {
            for (int i = 0; i < doctors.size(); i++) {
                Doctor* d = (doctors.getAll() + i);
                char didStr[50];
                my_itoa(d->getId(), didStr);
                if (my_strcmp(didStr, idStr) == 0 && d->checkPassword(pass)) {
                    doctorMenu(*d, patients, doctors, appointments, bills, prescriptions);
                    loggedIn = true;
                    break;
                }
            }
        }
        else if (choice == 3) {
            for (int i = 0; i < admins.size(); i++) {
                Admin* a = (admins.getAll() + i);
                char aidStr[50];
                my_itoa(a->getId(), aidStr);
                if (my_strcmp(aidStr, idStr) == 0 && a->checkPassword(pass)) {
                    adminMenu(patients, doctors, admins, appointments, bills, prescriptions);
                    loggedIn = true;
                    break;
                }
            }
        }

        if (!loggedIn) {
            attempts++;
            cout << "Login Failed!\n";
            if (attempts >= 3) {
                cout << "Account locked. Contact admin.\n";
                const char* role = (choice == 1) ? "Patient" : (choice == 2) ? "Doctor" : "Admin";
                FileHandler::logSecurity(role, idStr, "FAILED");
                return;
            }
        }
    }
}

void UI::patientMenu(Patient& patient, Storage<Patient>& patients, Storage<Doctor>& doctors,
                     Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions)
{
    char choiceStr[50];
    int choice;
    while (true) {
        cout << "\nWelcome, " << patient.getName() << "\nBalance: PKR " << patient.getBalance() << endl;
        cout << "1. Book Appointment\n2. Cancel Appointment\n3. View My Appointments\n";
        cout << "4. View My Medical Records\n5. View My Bills\n6. Pay Bill\n7. Top Up Balance\n8. Logout\nChoice: ";
        cin.getline(choiceStr, 50);
        choice = my_atoi(choiceStr);

        if (choice == 8) break;
        
        try {
            if (choice == 1) { // Book Appointment
                char didStr[50], date[50], timeSlot[50];
                cout << "Enter Doctor ID: "; cin.getline(didStr, 50);
                cout << "Enter Date (DD-MM-YYYY): "; cin.getline(date, 50);
                cout << "Enter Time (HH:00): "; cin.getline(timeSlot, 50);
                
                if (!Validator::isValidDate(date)) throw InvalidInputException("Invalid Date!");
                if (!Validator::isValidTimeSlot(timeSlot)) throw InvalidInputException("Invalid Time Slot!");
                
                int did = my_atoi(didStr);
                Doctor* d = doctors.find(did);
                if (!d) throw InvalidInputException("Doctor not found!");
                
                // Conflict check
                Appointment newApt(0, patient.getId(), did, date, timeSlot, "pending");
                for (int i = 0; i < appointments.size(); i++) {
                    Appointment* a = (appointments.getAll() + i);
                    if (*a == newApt) throw SlotUnavailableException("Slot already booked!");
                }
                
                int maxId = 0;
                for (int i = 0; i < appointments.size(); i++) {
                    if ((*(appointments.getAll() + i)).getId() > maxId) {
                        maxId = (*(appointments.getAll() + i)).getId();
                    }
                }
                
                Appointment finalApt(maxId + 1, patient.getId(), did, date, timeSlot, "pending");
                appointments.add(finalApt);
                FileHandler::appendAppointment(finalApt);
                cout << "Appointment booked successfully! ID: " << maxId + 1 << "\n";
            }
            else if (choice == 2) { // Cancel Appointment
                char aidStr[50];
                cout << "Enter Appointment ID to cancel: "; cin.getline(aidStr, 50);
                int aid = my_atoi(aidStr);
                Appointment* a = appointments.find(aid);
                if (!a) throw InvalidInputException("Appointment not found!");
                if (a->getPatientId() != patient.getId()) throw InvalidInputException("Not your appointment!");
                if (my_strcmp(a->getStatus(), "pending") != 0) throw InvalidInputException("Only pending appointments can be cancelled.");
                
                a->setStatus("cancelled");
                FileHandler::updateAppointment(*a);
                cout << "Appointment cancelled successfully.\n";
            }
            else if (choice == 3) { // View My Appointments
                for (int i = 0; i < appointments.size(); i++) {
                    Appointment* a = (appointments.getAll() + i);
                    if (a->getPatientId() == patient.getId()) {
                        a->display();
                    }
                }
            }
            else if (choice == 4) { // View My Medical Records
                for (int i = 0; i < prescriptions.size(); i++) {
                    Prescription* pr = (prescriptions.getAll() + i);
                    if (pr->getPatientId() == patient.getId()) {
                        pr->display();
                    }
                }
            }
            else if (choice == 5) { // View My Bills
                for (int i = 0; i < bills.size(); i++) {
                    Bill* b = (bills.getAll() + i);
                    if (b->getPatientId() == patient.getId()) {
                        b->display();
                    }
                }
            }
            else if (choice == 6) { // Pay Bill
                char bidStr[50];
                cout << "Enter Bill ID to pay: "; cin.getline(bidStr, 50);
                int bid = my_atoi(bidStr);
                Bill* b = bills.find(bid);
                if (!b) throw InvalidInputException("Bill not found!");
                if (b->getPatientId() != patient.getId()) throw InvalidInputException("Not your bill!");
                if (my_strcmp(b->getStatus(), "paid") == 0) throw InvalidInputException("Bill is already paid!");
                
                if (patient.getBalance() < b->getAmount()) throw InsufficientFundsException("Insufficient balance!");
                
                patient -= b->getAmount();
                b->setStatus("paid");
                FileHandler::updatePatient(patient);
                FileHandler::updateBill(*b);
                cout << "Bill paid successfully! Remaining balance: " << patient.getBalance() << "\n";
            }
            else if (choice == 7) { // Top Up Balance
                char amtStr[50];
                cout << "Enter amount to top up: "; cin.getline(amtStr, 50);
                double amt = 0.0;
                if (!Validator::isPositiveDouble(amtStr, amt)) throw InvalidInputException("Invalid amount!");
                patient += amt;
                FileHandler::updatePatient(patient);
                cout << "Balance updated successfully! New balance: " << patient.getBalance() << "\n";
            }
            else {
                cout << "Invalid choice!\n";
            }
        }
        catch (const HospitalException& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

void UI::doctorMenu(Doctor& doctor, Storage<Patient>& patients, Storage<Doctor>& doctors,
                    Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions)
{
    char choiceStr[50];
    int choice;
    
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    char today[50];
    strftime(today, sizeof(today), "%d-%m-%Y", now);
    
    while (true) {
        cout << "\nWelcome, Dr. " << doctor.getName() << endl;
        cout << "1. View Today's Appointments\n2. Mark Complete\n3. Mark No-Show\n";
        cout << "4. Write Prescription\n5. View Patient History\n6. Logout\nChoice: ";
        cin.getline(choiceStr, 50);
        choice = my_atoi(choiceStr);
        if (choice == 6) break;
        
        try {
            if (choice == 1) { // View Today's
                cout << "Appointments for today (" << today << "):\n";
                for (int i = 0; i < appointments.size(); i++) {
                    Appointment* a = (appointments.getAll() + i);
                    if (a->getDoctorId() == doctor.getId() && my_strcmp(a->getDate(), today) == 0) {
                        a->display();
                    }
                }
            }
            else if (choice == 2) { // Mark Complete
                char aidStr[50];
                cout << "Enter Appointment ID: "; cin.getline(aidStr, 50);
                int aid = my_atoi(aidStr);
                Appointment* a = appointments.find(aid);
                if (!a || a->getDoctorId() != doctor.getId()) throw InvalidInputException("Invalid appointment!");
                if (my_strcmp(a->getStatus(), "pending") != 0) throw InvalidInputException("Can only complete pending appointments.");
                
                a->setStatus("completed");
                FileHandler::updateAppointment(*a);
                cout << "Appointment marked as completed.\n";
            }
            else if (choice == 3) { // Mark No-Show
                char aidStr[50];
                cout << "Enter Appointment ID: "; cin.getline(aidStr, 50);
                int aid = my_atoi(aidStr);
                Appointment* a = appointments.find(aid);
                if (!a || a->getDoctorId() != doctor.getId()) throw InvalidInputException("Invalid appointment!");
                if (my_strcmp(a->getStatus(), "pending") != 0) throw InvalidInputException("Can only update pending appointments.");
                
                a->setStatus("no-show");
                FileHandler::updateAppointment(*a);
                cout << "Appointment marked as no-show.\n";
            }
            else if (choice == 4) { // Write Prescription
                char aidStr[50];
                cout << "Enter Appointment ID: "; cin.getline(aidStr, 50);
                int aid = my_atoi(aidStr);
                Appointment* a = appointments.find(aid);
                if (!a || a->getDoctorId() != doctor.getId()) throw InvalidInputException("Invalid appointment!");
                if (my_strcmp(a->getStatus(), "completed") != 0) throw InvalidInputException("Appointment must be completed to write prescription.");
                
                char meds[200], notes[200];
                cout << "Enter Medicines: "; cin.getline(meds, 200);
                cout << "Enter Notes: "; cin.getline(notes, 200);
                
                int maxId = 0;
                for (int i = 0; i < prescriptions.size(); i++) {
                    if ((*(prescriptions.getAll() + i)).getId() > maxId) {
                        maxId = (*(prescriptions.getAll() + i)).getId();
                    }
                }
                
                Prescription p(maxId + 1, aid, a->getPatientId(), doctor.getId(), today, meds, notes);
                prescriptions.add(p);
                FileHandler::appendPrescription(p);
                cout << "Prescription saved successfully!\n";
                
                // Generate Bill
                int maxBillId = 0;
                for (int i = 0; i < bills.size(); i++) {
                    if ((*(bills.getAll() + i)).getId() > maxBillId) {
                        maxBillId = (*(bills.getAll() + i)).getId();
                    }
                }
                Bill b(maxBillId + 1, a->getPatientId(), aid, doctor.getFee(), "unpaid", today);
                bills.add(b);
                FileHandler::appendBill(b);
                cout << "Bill of PKR " << doctor.getFee() << " generated for Patient ID " << a->getPatientId() << ".\n";
            }
            else if (choice == 5) { // View Patient History
                char pidStr[50];
                cout << "Enter Patient ID: "; cin.getline(pidStr, 50);
                int pid = my_atoi(pidStr);
                
                cout << "--- Patient " << pid << " History ---\n";
                for (int i = 0; i < prescriptions.size(); i++) {
                    Prescription* p = (prescriptions.getAll() + i);
                    if (p->getPatientId() == pid) {
                        p->display();
                        cout << "-----------------------\n";
                    }
                }
            }
            else {
                cout << "Invalid choice!\n";
            }
        }
        catch (const HospitalException& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

void UI::adminMenu(Storage<Patient>& patients, Storage<Doctor>& doctors, Storage<Admin>& admins,
                   Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions)
{
    char choiceStr[50];
    int choice;
    while (true) {
        cout << "\nAdmin Panel\n1. Add Doctor\n2. Remove Doctor\n3. View All Appointments (Sorted)\n4. Discharge Patient\n10. Logout\nChoice: ";
        cin.getline(choiceStr, 50);
        choice = my_atoi(choiceStr);
        if (choice == 10) break;
        
        try {
            if (choice == 1) { // Add Doctor
                char name[100], spec[100], contact[50], pass[100], feeStr[50];
                double fee = 0.0;
                int attempts = 0;
                bool valid = false;
                
                while (attempts < 3) {
                    cout << "Enter Name (max 50 chars): "; cin.getline(name, 100);
                    cout << "Enter Specialization (max 50 chars): "; cin.getline(spec, 100);
                    cout << "Enter Contact (11 digits): "; cin.getline(contact, 50);
                    cout << "Enter Password (min 6 chars): "; cin.getline(pass, 100);
                    cout << "Enter Consultation Fee: "; cin.getline(feeStr, 50);
                    
                    if (my_strlen(name) <= 50 && my_strlen(spec) <= 50 && 
                        Validator::isValidContact(contact) && Validator::isValidPassword(pass) &&
                        Validator::isPositiveDouble(feeStr, fee)) {
                        valid = true;
                        break;
                    }
                    cout << "Validation failed. Please check your inputs and try again.\n";
                    attempts++;
                }
                
                if (!valid) throw InvalidInputException("Failed to add doctor due to validation errors.");
                
                int maxId = 0;
                for (int i = 0; i < doctors.size(); i++) {
                    if ((*(doctors.getAll() + i)).getId() > maxId) {
                        maxId = (*(doctors.getAll() + i)).getId();
                    }
                }
                
                Doctor newDoc(maxId + 1, name, spec, contact, pass, fee);
                doctors.add(newDoc);
                FileHandler::appendDoctor(newDoc);
                cout << "Doctor added successfully. ID: " << maxId + 1 << "\n";
            }
            else if (choice == 2) { // Remove Doctor
                for (int i = 0; i < doctors.size(); i++) {
                    Doctor* d = (doctors.getAll() + i);
                    cout << "ID: " << d->getId() << " | Name: " << d->getName() 
                         << " | Spec: " << d->getSpecialization() << " | Fee: " << d->getFee() << endl;
                }
                
                char didStr[50];
                cout << "Enter Doctor ID to remove: "; cin.getline(didStr, 50);
                int did = my_atoi(didStr);
                
                // check for pending appointments
                bool hasPending = false;
                for (int i = 0; i < appointments.size(); i++) {
                    Appointment* a = (appointments.getAll() + i);
                    if (a->getDoctorId() == did && my_strcmp(a->getStatus(), "pending") == 0) {
                        hasPending = true;
                        break;
                    }
                }
                
                if (hasPending) {
                    cout << "Cannot remove doctor with pending appointments. Cancel or reassign them first.\n";
                } else {
                    doctors.remove(did);
                    FileHandler::deleteById("doctors.txt", did);
                    cout << "Doctor removed.\n";
                }
            }
            else if (choice == 3) { // View All Appointments (Sorted descending)
                if (appointments.size() == 0) {
                    cout << "No appointments to show.\n";
                    continue;
                }
                
                Appointment* arr = new Appointment[appointments.size()];
                for (int i = 0; i < appointments.size(); i++) {
                    *(arr + i) = *(appointments.getAll() + i);
                }
                for (int i = 0; i < appointments.size() - 1; i++) {
                    for (int j = 0; j < appointments.size() - i - 1; j++) {
                        if (compareDates((*(arr + j)).getDate(), (*(arr + j + 1)).getDate())) {
                            Appointment temp = *(arr + j);
                            *(arr + j) = *(arr + j + 1);
                            *(arr + j + 1) = temp;
                        }
                    }
                }
                
                cout << "ID | Patient Name | Doctor Name | Date | Time Slot | Status\n";
                for (int i = 0; i < appointments.size(); i++) {
                    Appointment a = *(arr + i);
                    cout << a.getId() << " | " << getPatientName(a.getPatientId(), patients) << " | "
                         << getDoctorName(a.getDoctorId(), doctors) << " | " << a.getDate() << " | "
                         << a.getTimeSlot() << " | " << a.getStatus() << "\n";
                }
                delete[] arr;
            }
            else if (choice == 4) { // Discharge Patient
                char pidStr[50];
                cout << "Enter Patient ID: "; cin.getline(pidStr, 50);
                int pid = my_atoi(pidStr);
                
                if (!patients.find(pid)) throw InvalidInputException("Patient not found!");
                
                // check unpaid bills
                bool unpaid = false;
                for (int i = 0; i < bills.size(); i++) {
                    Bill* b = (bills.getAll() + i);
                    if (b->getPatientId() == pid && my_strcmp(b->getStatus(), "unpaid") == 0) {
                        unpaid = true;
                        break;
                    }
                }
                if (unpaid) {
                    cout << "Cannot discharge patient with unpaid bills.\n";
                    continue;
                }
                
                // check pending appointments
                bool pending = false;
                for (int i = 0; i < appointments.size(); i++) {
                    Appointment* a = (appointments.getAll() + i);
                    if (a->getPatientId() == pid && my_strcmp(a->getStatus(), "pending") == 0) {
                        pending = true;
                        break;
                    }
                }
                if (pending) {
                    cout << "Cannot discharge patient with pending appointments.\n";
                    continue;
                }
                
                FileHandler::dischargePatient(pid, patients, appointments, bills, prescriptions);
                cout << "Patient discharged and archived successfully.\n";
            }
            else {
                cout << "Invalid choice!\n";
            }
        }
        catch (const HospitalException& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}
