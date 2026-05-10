#ifndef SFMLUI_H
#define SFMLUI_H

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <string>
#include <functional>
#include <vector>
#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"

using namespace std;

struct Button {
    sf::RectangleShape shape;
    sf::Text text;
    std::function<void()> onClick;
    bool isHovered;

    Button() : isHovered(false) {}
};

struct TextInput {
    sf::RectangleShape box;
    sf::Text text;
    std::string content;
    bool isActive;
    bool isPassword;
    sf::Text placeholder;

    TextInput() : isActive(false), isPassword(false) {}
};

class SFMLUI {
private:
    sf::RenderWindow window;
    sf::Font font;

    // Colors
    sf::Color primaryColor = sf::Color(41, 128, 185);   // Blue
    sf::Color secondaryColor = sf::Color(46, 204, 113); // Green
    sf::Color dangerColor = sf::Color(231, 76, 60);     // Red
    sf::Color backgroundColor = sf::Color(236, 240, 241);
    sf::Color textColor = sf::Color(44, 62, 80);
    sf::Color inputBgColor = sf::Color(255, 255, 255);

    // Current screen state
    enum Screen { LOGIN, PATIENT_DASH, DOCTOR_DASH, ADMIN_DASH };
    Screen currentScreen;
    int selectedRole; // 1=Patient, 2=Doctor, 3=Admin

    // Current logged in entities
    Patient* currentPatient;
    Doctor* currentDoctor;

    // Data references
    Storage<Patient>& patients;
    Storage<Doctor>& doctors;
    Storage<Admin>& admins;
    Storage<Appointment>& appointments;
    Storage<Bill>& bills;
    Storage<Prescription>& prescriptions;

    // UI Elements
    std::vector<Button> buttons;
    std::vector<TextInput> textInputs;
    sf::Text titleText;
    sf::Text messageText;
    float messageTimer;

    // Login fields
    string loginId, loginPassword;

    // Appointment booking fields
    string aptDoctorId, aptDate, aptTime;

    // Bill payment
    string billId;

    // Top up
    string topUpAmount;

    // Doctor add (admin)
    string docName, docSpec, docContact, docPass, docFee;

    // Prescription
    string presAptId, presMeds, presNotes;

    // Patient discharge
    string dischargeId;

    // Display lists
    vector<string> displayItems;
    int scrollOffset;

public:
    SFMLUI(Storage<Patient>& p, Storage<Doctor>& d, Storage<Admin>& a,
        Storage<Appointment>& apt, Storage<Bill>& b, Storage<Prescription>& pr);
    ~SFMLUI();

    void run();

private:
    void initWindow();
    void initFont();
    void drawLoginScreen();
    void drawPatientDashboard();
    void drawDoctorDashboard();
    void drawAdminDashboard();
    void handleEvents();
    void updateMessage(float deltaTime);
    void showMessage(const string& msg, bool isError = false);
    void setFontForAllText();
    // Setup functions for each screen
    void setupLoginScreen();
    void setupPatientScreen();
    void setupDoctorScreen();
    void setupAdminScreen();

    // Action functions
    void processLogin();
    void logout();

    // Patient actions
    void bookAppointment();
    void cancelAppointment();
    void viewPatientAppointments();
    void viewMedicalRecords();
    void viewPatientBills();
    void payBill();
    void topUpBalance();

    // Doctor actions
    void viewTodayAppointments();
    void markComplete();
    void markNoShow();
    void writePrescription();
    void viewPatientHistory();

    // Admin actions
    void addDoctor();
    void removeDoctor();
    void viewAllAppointments();
    void dischargePatient();

    // Helper functions
    void refreshDisplayList();
    void drawDisplayList();
    void drawInputFields();
    void drawButtons();
    string getPatientName(int id);
    string getDoctorName(int id);
    string getCurrentDate();
};

#endif
