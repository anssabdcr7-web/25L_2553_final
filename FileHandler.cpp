#define _CRT_SECURE_NO_WARNINGS
#include "FileHandler.h"
#include "Utils.h"
#include "HospitalException.h"
#include <fstream>
#include <iostream>
#include <ctime>

using namespace std;

// Helper to manually parse comma-separated line
static void parseLine(const char* line, char* tokens[], int maxTokens) {
    int tokenIndex = 0;
    int len = my_strlen(line);
    char* currentToken = new char[500];
    int cIndex = 0;
    
    for (int i = 0; i <= len; i++) {
        if (*(line + i) == ',' || *(line + i) == '\0') {
            *(currentToken + cIndex) = '\0';
            *(tokens + tokenIndex) = my_strdup(currentToken);
            tokenIndex++;
            cIndex = 0;
            if (tokenIndex >= maxTokens) break;
        } else {
            *(currentToken + cIndex) = *(line + i);
            cIndex++;
        }
    }
    delete[] currentToken;
    
    // Fill remaining tokens with empty string if any
    while (tokenIndex < maxTokens) {
        *(tokens + tokenIndex) = my_strdup("");
        tokenIndex++;
    }
}

// Free parsed tokens
static void freeTokens(char* tokens[], int count) {
    for (int i = 0; i < count; i++) {
        delete[] *(tokens + i);
    }
}

void FileHandler::loadPatients(Storage<Patient>& storage) 
{
    ifstream file("patients.txt");
    if (!file) throw FileNotFoundException("Error: patients.txt not found.");
    
    char line[1000];
    while (file.getline(line, 1000)) {
        if (my_strlen(line) == 0) continue;
        
        char* tokens[7];
        parseLine(line, tokens, 7);
        
        int id = my_atoi(tokens[0]);
        int age = my_atoi(tokens[2]);
        double balance = my_atof(tokens[6]);
        
        Patient p(id, tokens[1], age, tokens[3], tokens[4], tokens[5], balance);
        storage.add(p);
        
        freeTokens(tokens, 7);
    }
    file.close();
}

void FileHandler::loadDoctors(Storage<Doctor>& storage) 
{
    ifstream file("doctors.txt");
    if (!file) throw FileNotFoundException("Error: doctors.txt not found.");
    
    char line[1000];
    while (file.getline(line, 1000)) {
        if (my_strlen(line) == 0) continue;
        
        char* tokens[6];
        parseLine(line, tokens, 6);
        
        int id = my_atoi(tokens[0]);
        double fee = my_atof(tokens[5]);
        
        Doctor d(id, tokens[1], tokens[2], tokens[3], tokens[4], fee);
        storage.add(d);
        
        freeTokens(tokens, 6);
    }
    file.close();
}

void FileHandler::loadAdmins(Storage<Admin>& storage) 
{
    ifstream file("admin.txt");
    if (!file) throw FileNotFoundException("Error: admin.txt not found.");
    
    char line[1000];
    while (file.getline(line, 1000)) {
        if (my_strlen(line) == 0) continue;
        
        char* tokens[3];
        parseLine(line, tokens, 3);
        
        int id = my_atoi(tokens[0]);
        
        Admin a(id, tokens[1], tokens[2]);
        storage.add(a);
        
        freeTokens(tokens, 3);
    }
    file.close();
}

void FileHandler::loadAppointments(Storage<Appointment>& storage) 
{
    ifstream file("appointments.txt");
    if (!file) return; // Might be empty initially
    
    char line[1000];
    while (file.getline(line, 1000)) {
        if (my_strlen(line) == 0) continue;
        
        char* tokens[6];
        parseLine(line, tokens, 6);
        
        int aid = my_atoi(tokens[0]);
        int pid = my_atoi(tokens[1]);
        int did = my_atoi(tokens[2]);
        
        Appointment a(aid, pid, did, tokens[3], tokens[4], tokens[5]);
        storage.add(a);
        
        freeTokens(tokens, 6);
    }
    file.close();
}

void FileHandler::loadBills(Storage<Bill>& storage) 
{
    ifstream file("bills.txt");
    if (!file) return;
    
    char line[1000];
    while (file.getline(line, 1000)) {
        if (my_strlen(line) == 0) continue;
        
        char* tokens[6];
        parseLine(line, tokens, 6);
        
        int bid = my_atoi(tokens[0]);
        int pid = my_atoi(tokens[1]);
        int aid = my_atoi(tokens[2]);
        double amt = my_atof(tokens[3]);
        
        Bill b(bid, pid, aid, amt, tokens[4], tokens[5]);
        storage.add(b);
        
        freeTokens(tokens, 6);
    }
    file.close();
}

void FileHandler::loadPrescriptions(Storage<Prescription>& storage) 
{
    ifstream file("prescriptions.txt");
    if (!file) return;
    
    char line[2000];
    while (file.getline(line, 2000)) {
        if (my_strlen(line) == 0) continue;
        
        char* tokens[7];
        parseLine(line, tokens, 7);
        
        int prid = my_atoi(tokens[0]);
        int aid = my_atoi(tokens[1]);
        int pid = my_atoi(tokens[2]);
        int did = my_atoi(tokens[3]);
        
        Prescription p(prid, aid, pid, did, tokens[4], tokens[5], tokens[6]);
        storage.add(p);
        
        freeTokens(tokens, 7);
    }
    file.close();
}

static void appendToFile(const char* filename, const char* data) 
{
    ofstream file(filename, ios::app);
    if (file) {
        file << data << "\n";
    }
    file.close();
}

void FileHandler::appendPatient(const Patient& p) 
{
    char* str = p.toFileString();
    appendToFile("patients.txt", str);
    delete[] str;
}

void FileHandler::appendDoctor(const Doctor& d) 
{
    char* str = d.toFileString();
    appendToFile("doctors.txt", str);
    delete[] str;
}

void FileHandler::appendAppointment(const Appointment& a) 
{
    char* str = a.toFileString();
    appendToFile("appointments.txt", str);
    delete[] str;
}

void FileHandler::appendBill(const Bill& b) 
{
    char* str = b.toFileString();
    appendToFile("bills.txt", str);
    delete[] str;
}

void FileHandler::appendPrescription(const Prescription& p) 
{
    char* str = p.toFileString();
    appendToFile("prescriptions.txt", str);
    delete[] str;
}

void FileHandler::deleteById(const char* filename, int id) 
{
    ifstream infile(filename);
    if (!infile) return;

    char tempFilename[256];
    my_strcpy(tempFilename, "temp_");
    my_strconcat(tempFilename, filename);
    
    ofstream outfile(tempFilename);

    char line[1000];
    while (infile.getline(line, 1000)) {
        if (my_strlen(line) == 0) continue;
        
        int cIndex = 0;
        char idStr[50];
        
        for (int i = 0; i < my_strlen(line); i++) {
            if (*(line + i) == ',') {
                *(idStr + cIndex) = '\0';
                break;
            }
            *(idStr + cIndex) = *(line + i);
            cIndex++;
        }
        
        int lineId = my_atoi(idStr);
        if (lineId != id) {
            outfile << line << "\n";
        }
    }
    infile.close();
    outfile.close();

    remove(filename);
    rename(tempFilename, filename);
}

void FileHandler::updatePatient(const Patient& p) 
{
    deleteById("patients.txt", p.getId());
    appendPatient(p);
}

void FileHandler::updateAppointment(const Appointment& a) 
{
    deleteById("appointments.txt", a.getId());
    appendAppointment(a);
}

void FileHandler::updateBill(const Bill& b) 
{
    deleteById("bills.txt", b.getId());
    appendBill(b);
}

void FileHandler::logSecurity(const char* role, const char* enteredId, const char* result) 
{
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    char dateStr[100];
    strftime(dateStr, sizeof(dateStr), "%d-%m-%Y %H:%M:%S", now);

    char buffer[500];
    my_strcpy(buffer, dateStr);
    my_strconcat(buffer, ",");
    my_strconcat(buffer, role);
    my_strconcat(buffer, ",");
    my_strconcat(buffer, enteredId);
    my_strconcat(buffer, ",");
    my_strconcat(buffer, result);

    appendToFile("security_log.txt", buffer);
}

void FileHandler::dischargePatient(int patientId, Storage<Patient>& patients, Storage<Appointment>& appointments, 
                                   Storage<Bill>& bills, Storage<Prescription>& prescriptions)
{
    // Find patient
    Patient* p = patients.find(patientId);
    if (p) {
        char* str = p->toFileString();
        appendToFile("discharged.txt", str);
        delete[] str;
        patients.remove(patientId);
        deleteById("patients.txt", patientId);
    }
    
    // Remove appointments for this patient
    for (int i = appointments.size() - 1; i >= 0; i--) {
        Appointment* a = (appointments.getAll() + i);
        if (a->getPatientId() == patientId) {
            deleteById("appointments.txt", a->getId());
            appointments.remove(a->getId());
        }
    }
    
    // Remove bills
    for (int i = bills.size() - 1; i >= 0; i--) {
        Bill* b = (bills.getAll() + i);
        if (b->getPatientId() == patientId) {
            deleteById("bills.txt", b->getId());
            bills.remove(b->getId());
        }
    }
    
    // Remove prescriptions
    for (int i = prescriptions.size() - 1; i >= 0; i--) {
        Prescription* pr = (prescriptions.getAll() + i);
        if (pr->getPatientId() == patientId) {
            deleteById("prescriptions.txt", pr->getId());
            prescriptions.remove(pr->getId());
        }
    }
}