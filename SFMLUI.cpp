////////// SFMLUI.cpp //////////
#define _CRT_SECURE_NO_WARNINGS
#include "SFMLUI.h"
#include "Utils.h"
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"
#include <sstream>
#include <ctime>
#include <string>
#include <iostream>

using namespace std;

// Compare dates function
static bool compareDates(const char* date1, const char* date2) {
    if (!date1 || !date2) return false;
    char temp[5];

    temp[0] = *(date1 + 6); temp[1] = *(date1 + 7); temp[2] = *(date1 + 8); temp[3] = *(date1 + 9); temp[4] = '\0';
    int y1 = my_atoi(temp);
    temp[0] = *(date2 + 6); temp[1] = *(date2 + 7); temp[2] = *(date2 + 8); temp[3] = *(date2 + 9); temp[4] = '\0';
    int y2 = my_atoi(temp);
    if (y1 != y2) return y1 < y2;

    temp[0] = *(date1 + 3); temp[1] = *(date1 + 4); temp[2] = '\0';
    int m1 = my_atoi(temp);
    temp[0] = *(date2 + 3); temp[1] = *(date2 + 4); temp[2] = '\0';
    int m2 = my_atoi(temp);
    if (m1 != m2) return m1 < m2;

    temp[0] = *(date1 + 0); temp[1] = *(date1 + 1); temp[2] = '\0';
    int d1 = my_atoi(temp);
    temp[0] = *(date2 + 0); temp[1] = *(date2 + 1); temp[2] = '\0';
    int d2 = my_atoi(temp);
    return d1 < d2;
}

// Constructor
SFMLUI::SFMLUI(Storage<Patient>& p, Storage<Doctor>& d, Storage<Admin>& a,
    Storage<Appointment>& apt, Storage<Bill>& b, Storage<Prescription>& pr)
    : patients(p), doctors(d), admins(a), appointments(apt), bills(b), prescriptions(pr),
    currentScreen(LOGIN), selectedRole(1), currentPatient(nullptr), currentDoctor(nullptr),
    scrollOffset(0), messageTimer(0) {

    window.create(sf::VideoMode(1024, 768), "MediCore Hospital Management System");
    window.setFramerateLimit(60);

    // Load font
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        if (!font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
            cout << "WARNING: Could not load font!" << endl;
        }
    }

    titleText.setFont(font);
    titleText.setCharacterSize(36);
    titleText.setFillColor(sf::Color(41, 128, 185));
    titleText.setPosition(1024 / 2 - 200, 20);

    messageText.setFont(font);
    messageText.setCharacterSize(16);
    messageText.setFillColor(sf::Color(231, 76, 60));
    messageText.setPosition(20, 720);

    setupLoginScreen();
}

SFMLUI::~SFMLUI() {}

void SFMLUI::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();

        if (messageTimer > 0) {
            messageTimer -= deltaTime;
            if (messageTimer <= 0) messageText.setString("");
        }

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            // Handle text input
            if (event.type == sf::Event::TextEntered) {
                for (auto& input : textInputs) {
                    if (input.isActive) {
                        if (event.text.unicode == 8) { // Backspace
                            if (!input.content.empty()) {
                                input.content.pop_back();
                            }
                        }
                        else if (event.text.unicode == 13) { // Enter
                            input.isActive = false;
                        }
                        else if (event.text.unicode >= 32 && event.text.unicode < 128) {
                            input.content += static_cast<char>(event.text.unicode);
                        }
                        // Update display text
                        if (input.isPassword) {
                            input.text.setString(string(input.content.size(), '*'));
                        }
                        else {
                            input.text.setString(input.content);
                        }
                    }
                }
            }

            // Handle mouse click
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                // Check text input clicks
                bool inputClicked = false;
                for (auto& input : textInputs) {
                    if (input.box.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                        input.isActive = true;
                        inputClicked = true;
                    }
                    else {
                        input.isActive = false;
                    }
                }

                // Check button clicks (only if no input was clicked)
                if (!inputClicked) {
                    for (auto& btn : buttons) {
                        if (btn.shape.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                            if (btn.onClick) btn.onClick();
                            break;
                        }
                    }
                }
            }

            // Handle mouse wheel
            if (event.type == sf::Event::MouseWheelScrolled) {
                scrollOffset += static_cast<int>(event.mouseWheelScroll.delta * -20);
                if (scrollOffset < 0) scrollOffset = 0;
            }
        }

        window.clear(sf::Color(236, 240, 241));

        switch (currentScreen) {
        case LOGIN: drawLoginScreen(); break;
        case PATIENT_DASH: drawPatientDashboard(); break;
        case DOCTOR_DASH: drawDoctorDashboard(); break;
        case ADMIN_DASH: drawAdminDashboard(); break;
        }

        window.draw(messageText);
        window.display();
    }
}

void SFMLUI::setupLoginScreen() {
    buttons.clear();
    textInputs.clear();
    titleText.setString("MediCore Hospital Management System");

    // Role buttons
    Button patientBtn, doctorBtn, adminBtn;

    patientBtn.shape.setSize(sf::Vector2f(200, 50));
    patientBtn.shape.setPosition(1024 / 2 - 320, 150);
    patientBtn.shape.setFillColor(selectedRole == 1 ? sf::Color(41, 128, 185) : sf::Color(189, 195, 199));
    patientBtn.text.setFont(font);
    patientBtn.text.setString("Patient");
    patientBtn.text.setCharacterSize(20);
    patientBtn.text.setFillColor(sf::Color::White);
    patientBtn.text.setPosition(1024 / 2 - 320 + 60, 162);
    patientBtn.onClick = [this]() { selectedRole = 1; setupLoginScreen(); };
    buttons.push_back(patientBtn);

    doctorBtn.shape.setSize(sf::Vector2f(200, 50));
    doctorBtn.shape.setPosition(1024 / 2 - 100, 150);
    doctorBtn.shape.setFillColor(selectedRole == 2 ? sf::Color(41, 128, 185) : sf::Color(189, 195, 199));
    doctorBtn.text.setFont(font);
    doctorBtn.text.setString("Doctor");
    doctorBtn.text.setCharacterSize(20);
    doctorBtn.text.setFillColor(sf::Color::White);
    doctorBtn.text.setPosition(1024 / 2 - 100 + 60, 162);
    doctorBtn.onClick = [this]() { selectedRole = 2; setupLoginScreen(); };
    buttons.push_back(doctorBtn);

    adminBtn.shape.setSize(sf::Vector2f(200, 50));
    adminBtn.shape.setPosition(1024 / 2 + 120, 150);
    adminBtn.shape.setFillColor(selectedRole == 3 ? sf::Color(41, 128, 185) : sf::Color(189, 195, 199));
    adminBtn.text.setFont(font);
    adminBtn.text.setString("Admin");
    adminBtn.text.setCharacterSize(20);
    adminBtn.text.setFillColor(sf::Color::White);
    adminBtn.text.setPosition(1024 / 2 + 120 + 60, 162);
    adminBtn.onClick = [this]() { selectedRole = 3; setupLoginScreen(); };
    buttons.push_back(adminBtn);

    // ID Input
    TextInput idInput;
    idInput.box.setSize(sf::Vector2f(300, 40));
    idInput.box.setPosition(1024 / 2 - 150, 250);
    idInput.box.setFillColor(sf::Color::White);
    idInput.box.setOutlineThickness(1);
    idInput.box.setOutlineColor(sf::Color::Black);
    idInput.text.setFont(font);
    idInput.text.setCharacterSize(18);
    idInput.text.setFillColor(sf::Color(44, 62, 80));
    idInput.text.setPosition(1024 / 2 - 145, 258);
    idInput.placeholder.setFont(font);
    idInput.placeholder.setString("ID");
    idInput.placeholder.setCharacterSize(18);
    idInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    idInput.placeholder.setPosition(1024 / 2 - 145, 258);
    idInput.isActive = false;
    textInputs.push_back(idInput);

    // Password Input
    TextInput passInput;
    passInput.box.setSize(sf::Vector2f(300, 40));
    passInput.box.setPosition(1024 / 2 - 150, 310);
    passInput.box.setFillColor(sf::Color::White);
    passInput.box.setOutlineThickness(1);
    passInput.box.setOutlineColor(sf::Color::Black);
    passInput.text.setFont(font);
    passInput.text.setCharacterSize(18);
    passInput.text.setFillColor(sf::Color(44, 62, 80));
    passInput.text.setPosition(1024 / 2 - 145, 318);
    passInput.placeholder.setFont(font);
    passInput.placeholder.setString("Password");
    passInput.placeholder.setCharacterSize(18);
    passInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    passInput.placeholder.setPosition(1024 / 2 - 145, 318);
    passInput.isPassword = true;
    passInput.isActive = false;
    textInputs.push_back(passInput);

    // Login button
    Button loginBtn;
    loginBtn.shape.setSize(sf::Vector2f(150, 45));
    loginBtn.shape.setPosition(1024 / 2 - 75, 380);
    loginBtn.shape.setFillColor(sf::Color(46, 204, 113));
    loginBtn.text.setFont(font);
    loginBtn.text.setString("Login");
    loginBtn.text.setCharacterSize(20);
    loginBtn.text.setFillColor(sf::Color::White);
    loginBtn.text.setPosition(1024 / 2 - 30, 392);
    loginBtn.onClick = [this]() { processLogin(); };
    buttons.push_back(loginBtn);

    // Exit button
    Button exitBtn;
    exitBtn.shape.setSize(sf::Vector2f(150, 45));
    exitBtn.shape.setPosition(1024 / 2 - 75, 450);
    exitBtn.shape.setFillColor(sf::Color(231, 76, 60));
    exitBtn.text.setFont(font);
    exitBtn.text.setString("Exit");
    exitBtn.text.setCharacterSize(20);
    exitBtn.text.setFillColor(sf::Color::White);
    exitBtn.text.setPosition(1024 / 2 - 25, 462);
    exitBtn.onClick = [this]() { window.close(); };
    buttons.push_back(exitBtn);
}

void SFMLUI::drawLoginScreen() {
    window.draw(titleText);
    for (auto& btn : buttons) {
        window.draw(btn.shape);
        window.draw(btn.text);
    }
    for (auto& input : textInputs) {
        window.draw(input.box);
        if (!input.isActive && input.content.empty()) {
            window.draw(input.placeholder);
        }
        else {
            window.draw(input.text);
        }
    }
}

void SFMLUI::drawPatientDashboard() {
    window.draw(titleText);
    for (auto& btn : buttons) {
        window.draw(btn.shape);
        window.draw(btn.text);
    }
    for (auto& input : textInputs) {
        window.draw(input.box);
        if (!input.isActive && input.content.empty()) {
            window.draw(input.placeholder);
        }
        else {
            window.draw(input.text);
        }
    }
    drawDisplayList();
}

void SFMLUI::drawDoctorDashboard() {
    window.draw(titleText);
    for (auto& btn : buttons) {
        window.draw(btn.shape);
        window.draw(btn.text);
    }
    for (auto& input : textInputs) {
        window.draw(input.box);
        if (!input.isActive && input.content.empty()) {
            window.draw(input.placeholder);
        }
        else {
            window.draw(input.text);
        }
    }
    drawDisplayList();
}

void SFMLUI::drawAdminDashboard() {
    window.draw(titleText);
    for (auto& btn : buttons) {
        window.draw(btn.shape);
        window.draw(btn.text);
    }
    for (auto& input : textInputs) {
        window.draw(input.box);
        if (!input.isActive && input.content.empty()) {
            window.draw(input.placeholder);
        }
        else {
            window.draw(input.text);
        }
    }
    drawDisplayList();
}

void SFMLUI::drawDisplayList() {
    if (displayItems.empty()) return;
    float yStart = 300, lineHeight = 25;
    for (size_t i = 0; i < displayItems.size(); i++) {
        float yPos = yStart + i * lineHeight - scrollOffset;
        if (yPos > 100 && yPos < 700) {
            sf::Text itemText;
            itemText.setFont(font);
            itemText.setString(displayItems[i]);
            itemText.setCharacterSize(14);
            itemText.setFillColor(sf::Color(44, 62, 80));
            itemText.setPosition(20, yPos);
            window.draw(itemText);
        }
    }
}

void SFMLUI::setupPatientScreen() {
    buttons.clear();
    textInputs.clear();
    displayItems.clear();
    scrollOffset = 0;

    string balanceStr = to_string((int)currentPatient->getBalance());
    titleText.setString("Patient Dashboard - " + string(currentPatient->getName()) +
        " | Balance: PKR " + balanceStr);

    float yPos = 100;
    vector<pair<string, function<void()>>> actions = {
        {"Book Appointment", [this]() { bookAppointment(); }},
        {"Cancel Appointment", [this]() { cancelAppointment(); }},
        {"View Appointments", [this]() { viewPatientAppointments(); }},
        {"View Medical Records", [this]() { viewMedicalRecords(); }},
        {"View Bills", [this]() { viewPatientBills(); }},
        {"Pay Bill", [this]() { payBill(); }},
        {"Top Up Balance", [this]() { topUpBalance(); }},
        {"Logout", [this]() { logout(); }}
    };
    for (auto& action : actions) {
        Button btn;
        btn.shape.setSize(sf::Vector2f(250, 45));
        btn.shape.setPosition(1024 / 2 - 125, yPos);
        btn.shape.setFillColor(sf::Color(41, 128, 185));
        btn.text.setFont(font);
        btn.text.setString(action.first);
        btn.text.setCharacterSize(18);
        btn.text.setFillColor(sf::Color::White);
        btn.text.setPosition(1024 / 2 - 100, yPos + 12);
        btn.onClick = action.second;
        buttons.push_back(btn);
        yPos += 60;
    }
}

void SFMLUI::setupDoctorScreen() {
    buttons.clear();
    textInputs.clear();
    displayItems.clear();
    titleText.setString("Doctor Dashboard - Dr. " + string(currentDoctor->getName()));

    float yPos = 100;
    vector<pair<string, function<void()>>> actions = {
        {"View Today's Appointments", [this]() { viewTodayAppointments(); }},
        {"Mark Complete", [this]() { markComplete(); }},
        {"Mark No-Show", [this]() { markNoShow(); }},
        {"Write Prescription", [this]() { writePrescription(); }},
        {"View Patient History", [this]() { viewPatientHistory(); }},
        {"Logout", [this]() { logout(); }}
    };
    for (auto& action : actions) {
        Button btn;
        btn.shape.setSize(sf::Vector2f(250, 45));
        btn.shape.setPosition(1024 / 2 - 125, yPos);
        btn.shape.setFillColor(sf::Color(41, 128, 185));
        btn.text.setFont(font);
        btn.text.setString(action.first);
        btn.text.setCharacterSize(18);
        btn.text.setFillColor(sf::Color::White);
        btn.text.setPosition(1024 / 2 - 100, yPos + 12);
        btn.onClick = action.second;
        buttons.push_back(btn);
        yPos += 60;
    }
}

void SFMLUI::setupAdminScreen() {
    buttons.clear();
    textInputs.clear();
    displayItems.clear();
    titleText.setString("Admin Dashboard");

    float yPos = 100;
    vector<pair<string, function<void()>>> actions = {
        {"Add Doctor", [this]() { addDoctor(); }},
        {"Remove Doctor", [this]() { removeDoctor(); }},
        {"View All Appointments", [this]() { viewAllAppointments(); }},
        {"Discharge Patient", [this]() { dischargePatient(); }},
        {"Logout", [this]() { logout(); }}
    };
    for (auto& action : actions) {
        Button btn;
        btn.shape.setSize(sf::Vector2f(250, 45));
        btn.shape.setPosition(1024 / 2 - 125, yPos);
        btn.shape.setFillColor(sf::Color(41, 128, 185));
        btn.text.setFont(font);
        btn.text.setString(action.first);
        btn.text.setCharacterSize(18);
        btn.text.setFillColor(sf::Color::White);
        btn.text.setPosition(1024 / 2 - 100, yPos + 12);
        btn.onClick = action.second;
        buttons.push_back(btn);
        yPos += 60;
    }
}

void SFMLUI::processLogin() {
    string id = textInputs[0].content;
    string pass = textInputs[1].content;
    bool loggedIn = false;

    if (selectedRole == 1) {
        for (int i = 0; i < patients.size(); i++) {
            Patient* p = (patients.getAll() + i);
            char pidStr[50];
            my_itoa(p->getId(), pidStr);
            if (my_strcmp(pidStr, id.c_str()) == 0 && p->checkPassword(pass.c_str())) {
                currentPatient = p;
                loggedIn = true;
                break;
            }
        }
        if (loggedIn) {
            currentScreen = PATIENT_DASH;
            setupPatientScreen();
            showMessage("Welcome " + string(currentPatient->getName()));
        }
    }
    else if (selectedRole == 2) {
        for (int i = 0; i < doctors.size(); i++) {
            Doctor* d = (doctors.getAll() + i);
            char didStr[50];
            my_itoa(d->getId(), didStr);
            if (my_strcmp(didStr, id.c_str()) == 0 && d->checkPassword(pass.c_str())) {
                currentDoctor = d;
                loggedIn = true;
                break;
            }
        }
        if (loggedIn) {
            currentScreen = DOCTOR_DASH;
            setupDoctorScreen();
            showMessage("Welcome Dr. " + string(currentDoctor->getName()));
        }
    }
    else if (selectedRole == 3) {
        for (int i = 0; i < admins.size(); i++) {
            Admin* a = (admins.getAll() + i);
            char aidStr[50];
            my_itoa(a->getId(), aidStr);
            if (my_strcmp(aidStr, id.c_str()) == 0 && a->checkPassword(pass.c_str())) {
                loggedIn = true;
                break;
            }
        }
        if (loggedIn) {
            currentScreen = ADMIN_DASH;
            setupAdminScreen();
            showMessage("Welcome Admin");
        }
    }
    if (!loggedIn) {
        showMessage("Invalid ID or Password!", true);
        textInputs[0].content = "";
        textInputs[1].content = "";
        textInputs[0].text.setString("");
        textInputs[1].text.setString("");
    }
}

void SFMLUI::showMessage(const string& msg, bool isError) {
    messageText.setString(msg);
    messageText.setFillColor(isError ? sf::Color(231, 76, 60) : sf::Color(46, 204, 113));
    messageTimer = 3.0f;
}

void SFMLUI::logout() {
    currentPatient = nullptr;
    currentDoctor = nullptr;
    currentScreen = LOGIN;
    setupLoginScreen();
    showMessage("Logged out");
}

// ============ PATIENT FUNCTIONS ============

void SFMLUI::bookAppointment() {
    buttons.clear();
    textInputs.clear();
    displayItems.clear();

    // Create input fields
    TextInput didInput, dateInput, timeInput;

    didInput.box.setSize(sf::Vector2f(300, 40));
    didInput.box.setPosition(1024 / 2 - 150, 100);
    didInput.box.setFillColor(sf::Color::White);
    didInput.box.setOutlineThickness(1);
    didInput.box.setOutlineColor(sf::Color::Black);
    didInput.text.setFont(font);
    didInput.text.setCharacterSize(18);
    didInput.text.setFillColor(sf::Color(44, 62, 80));
    didInput.text.setPosition(1024 / 2 - 145, 108);
    didInput.placeholder.setFont(font);
    didInput.placeholder.setString("Doctor ID");
    didInput.placeholder.setCharacterSize(18);
    didInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    didInput.placeholder.setPosition(1024 / 2 - 145, 108);
    didInput.isActive = false;
    textInputs.push_back(didInput);

    dateInput.box.setSize(sf::Vector2f(300, 40));
    dateInput.box.setPosition(1024 / 2 - 150, 160);
    dateInput.box.setFillColor(sf::Color::White);
    dateInput.box.setOutlineThickness(1);
    dateInput.box.setOutlineColor(sf::Color::Black);
    dateInput.text.setFont(font);
    dateInput.text.setCharacterSize(18);
    dateInput.text.setFillColor(sf::Color(44, 62, 80));
    dateInput.text.setPosition(1024 / 2 - 145, 168);
    dateInput.placeholder.setFont(font);
    dateInput.placeholder.setString("Date (DD-MM-YYYY)");
    dateInput.placeholder.setCharacterSize(18);
    dateInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    dateInput.placeholder.setPosition(1024 / 2 - 145, 168);
    dateInput.isActive = false;
    textInputs.push_back(dateInput);

    timeInput.box.setSize(sf::Vector2f(300, 40));
    timeInput.box.setPosition(1024 / 2 - 150, 220);
    timeInput.box.setFillColor(sf::Color::White);
    timeInput.box.setOutlineThickness(1);
    timeInput.box.setOutlineColor(sf::Color::Black);
    timeInput.text.setFont(font);
    timeInput.text.setCharacterSize(18);
    timeInput.text.setFillColor(sf::Color(44, 62, 80));
    timeInput.text.setPosition(1024 / 2 - 145, 228);
    timeInput.placeholder.setFont(font);
    timeInput.placeholder.setString("Time (09:00,10:00,...16:00)");
    timeInput.placeholder.setCharacterSize(18);
    timeInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    timeInput.placeholder.setPosition(1024 / 2 - 145, 228);
    timeInput.isActive = false;
    textInputs.push_back(timeInput);

    Button confirmBtn, cancelBtn;
    confirmBtn.shape.setSize(sf::Vector2f(120, 45));
    confirmBtn.shape.setPosition(1024 / 2 - 130, 290);
    confirmBtn.shape.setFillColor(sf::Color(46, 204, 113));
    confirmBtn.text.setFont(font);
    confirmBtn.text.setString("Book");
    confirmBtn.text.setCharacterSize(18);
    confirmBtn.text.setFillColor(sf::Color::White);
    confirmBtn.text.setPosition(1024 / 2 - 105, 302);
    confirmBtn.onClick = [this]() {
        try {
            int did = my_atoi(textInputs[0].content.c_str());
            string date = textInputs[1].content;
            string time = textInputs[2].content;

            if (!Validator::isValidDate(date.c_str())) throw InvalidInputException("Invalid Date! Use DD-MM-YYYY");
            if (!Validator::isValidTimeSlot(time.c_str())) throw InvalidInputException("Invalid Time! Use HH:00 (09:00-16:00)");

            Doctor* d = doctors.find(did);
            if (!d) throw InvalidInputException("Doctor not found!");

            Appointment newApt(0, currentPatient->getId(), did, date.c_str(), time.c_str(), "pending");
            for (int i = 0; i < appointments.size(); i++) {
                Appointment* a = (appointments.getAll() + i);
                if (*a == newApt) throw SlotUnavailableException("Time slot already booked!");
            }

            int maxId = 0;
            for (int i = 0; i < appointments.size(); i++) {
                if ((*(appointments.getAll() + i)).getId() > maxId) maxId = (*(appointments.getAll() + i)).getId();
            }

            Appointment finalApt(maxId + 1, currentPatient->getId(), did, date.c_str(), time.c_str(), "pending");
            appointments.add(finalApt);
            FileHandler::appendAppointment(finalApt);
            showMessage("Appointment booked! ID: " + to_string(maxId + 1));
            setupPatientScreen();
        }
        catch (const HospitalException& e) {
            showMessage(e.what(), true);
        }
        };
    buttons.push_back(confirmBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 290);
    cancelBtn.shape.setFillColor(sf::Color(231, 76, 60));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Cancel");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 302);
    cancelBtn.onClick = [this]() { setupPatientScreen(); };
    buttons.push_back(cancelBtn);
}

void SFMLUI::cancelAppointment() {
    buttons.clear();
    textInputs.clear();
    displayItems.clear();

    TextInput aptInput;
    aptInput.box.setSize(sf::Vector2f(300, 40));
    aptInput.box.setPosition(1024 / 2 - 150, 100);
    aptInput.box.setFillColor(sf::Color::White);
    aptInput.box.setOutlineThickness(1);
    aptInput.box.setOutlineColor(sf::Color::Black);
    aptInput.text.setFont(font);
    aptInput.text.setCharacterSize(18);
    aptInput.text.setFillColor(sf::Color(44, 62, 80));
    aptInput.text.setPosition(1024 / 2 - 145, 108);
    aptInput.placeholder.setFont(font);
    aptInput.placeholder.setString("Appointment ID");
    aptInput.placeholder.setCharacterSize(18);
    aptInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    aptInput.placeholder.setPosition(1024 / 2 - 145, 108);
    aptInput.isActive = false;
    textInputs.push_back(aptInput);

    Button confirmBtn, cancelBtn;
    confirmBtn.shape.setSize(sf::Vector2f(120, 45));
    confirmBtn.shape.setPosition(1024 / 2 - 130, 170);
    confirmBtn.shape.setFillColor(sf::Color(231, 76, 60));
    confirmBtn.text.setFont(font);
    confirmBtn.text.setString("Cancel");
    confirmBtn.text.setCharacterSize(18);
    confirmBtn.text.setFillColor(sf::Color::White);
    confirmBtn.text.setPosition(1024 / 2 - 105, 182);
    confirmBtn.onClick = [this]() {
        try {
            int aid = my_atoi(textInputs[0].content.c_str());
            Appointment* a = appointments.find(aid);
            if (!a) throw InvalidInputException("Appointment not found!");
            if (a->getPatientId() != currentPatient->getId()) throw InvalidInputException("Not your appointment!");
            if (my_strcmp(a->getStatus(), "pending") != 0) throw InvalidInputException("Only pending appointments can be cancelled!");

            a->setStatus("cancelled");
            FileHandler::updateAppointment(*a);
            showMessage("Appointment cancelled!");
            setupPatientScreen();
        }
        catch (const HospitalException& e) {
            showMessage(e.what(), true);
        }
        };
    buttons.push_back(confirmBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 170);
    cancelBtn.shape.setFillColor(sf::Color(41, 128, 185));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Back");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 182);
    cancelBtn.onClick = [this]() { setupPatientScreen(); };
    buttons.push_back(cancelBtn);
}

void SFMLUI::viewPatientAppointments() {
    displayItems.clear();
    displayItems.push_back("=== My Appointments ===");
    displayItems.push_back("");
    for (int i = 0; i < appointments.size(); i++) {
        Appointment* a = (appointments.getAll() + i);
        if (a->getPatientId() == currentPatient->getId()) {
            stringstream ss;
            ss << "ID:" << a->getId() << " | Doctor:" << getDoctorName(a->getDoctorId())
                << " | " << a->getDate() << " " << a->getTimeSlot() << " | " << a->getStatus();
            displayItems.push_back(ss.str());
        }
    }
    if (displayItems.size() == 2) displayItems.push_back("No appointments found");
}

void SFMLUI::viewMedicalRecords() {
    displayItems.clear();
    displayItems.push_back("=== Medical Records ===");
    displayItems.push_back("");
    for (int i = 0; i < prescriptions.size(); i++) {
        Prescription* pr = (prescriptions.getAll() + i);
        if (pr->getPatientId() == currentPatient->getId()) {
            stringstream ss;
            ss << pr->getDate() << " | Dr:" << getDoctorName(pr->getDoctorId());
            displayItems.push_back(ss.str());
            displayItems.push_back("  Medicines: " + string(pr->getMedicines()));
            if (strlen(pr->getNotes()) > 0) {
                displayItems.push_back("  Notes: " + string(pr->getNotes()));
            }
            displayItems.push_back("---");
        }
    }
    if (displayItems.size() == 2) displayItems.push_back("No medical records found");
}

void SFMLUI::viewPatientBills() {
    displayItems.clear();
    displayItems.push_back("=== My Bills ===");
    displayItems.push_back("");
    for (int i = 0; i < bills.size(); i++) {
        Bill* b = (bills.getAll() + i);
        if (b->getPatientId() == currentPatient->getId()) {
            stringstream ss;
            ss << "ID:" << b->getId() << " | Amount: PKR " << b->getAmount() << " | " << b->getStatus();
            displayItems.push_back(ss.str());
        }
    }
    if (displayItems.size() == 2) displayItems.push_back("No bills found");
}

void SFMLUI::payBill() {
    buttons.clear();
    textInputs.clear();

    TextInput billInput;
    billInput.box.setSize(sf::Vector2f(300, 40));
    billInput.box.setPosition(1024 / 2 - 150, 100);
    billInput.box.setFillColor(sf::Color::White);
    billInput.box.setOutlineThickness(1);
    billInput.box.setOutlineColor(sf::Color::Black);
    billInput.text.setFont(font);
    billInput.text.setCharacterSize(18);
    billInput.text.setFillColor(sf::Color(44, 62, 80));
    billInput.text.setPosition(1024 / 2 - 145, 108);
    billInput.placeholder.setFont(font);
    billInput.placeholder.setString("Bill ID");
    billInput.placeholder.setCharacterSize(18);
    billInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    billInput.placeholder.setPosition(1024 / 2 - 145, 108);
    billInput.isActive = false;
    textInputs.push_back(billInput);

    Button payBtn, cancelBtn;
    payBtn.shape.setSize(sf::Vector2f(120, 45));
    payBtn.shape.setPosition(1024 / 2 - 130, 170);
    payBtn.shape.setFillColor(sf::Color(46, 204, 113));
    payBtn.text.setFont(font);
    payBtn.text.setString("Pay");
    payBtn.text.setCharacterSize(18);
    payBtn.text.setFillColor(sf::Color::White);
    payBtn.text.setPosition(1024 / 2 - 105, 182);
    payBtn.onClick = [this]() {
        try {
            int bid = my_atoi(textInputs[0].content.c_str());
            Bill* b = bills.find(bid);
            if (!b) throw InvalidInputException("Bill not found!");
            if (b->getPatientId() != currentPatient->getId()) throw InvalidInputException("Not your bill!");
            if (my_strcmp(b->getStatus(), "paid") == 0) throw InvalidInputException("Bill already paid!");
            if (currentPatient->getBalance() < b->getAmount()) throw InsufficientFundsException("Insufficient balance!");

            *currentPatient -= b->getAmount();
            b->setStatus("paid");
            FileHandler::updatePatient(*currentPatient);
            FileHandler::updateBill(*b);
            showMessage("Paid! Balance: PKR " + to_string((int)currentPatient->getBalance()));
            setupPatientScreen();
        }
        catch (const HospitalException& e) {
            showMessage(e.what(), true);
        }
        };
    buttons.push_back(payBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 170);
    cancelBtn.shape.setFillColor(sf::Color(41, 128, 185));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Back");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 182);
    cancelBtn.onClick = [this]() { setupPatientScreen(); };
    buttons.push_back(cancelBtn);
}

void SFMLUI::topUpBalance() {
    buttons.clear();
    textInputs.clear();

    TextInput amtInput;
    amtInput.box.setSize(sf::Vector2f(300, 40));
    amtInput.box.setPosition(1024 / 2 - 150, 100);
    amtInput.box.setFillColor(sf::Color::White);
    amtInput.box.setOutlineThickness(1);
    amtInput.box.setOutlineColor(sf::Color::Black);
    amtInput.text.setFont(font);
    amtInput.text.setCharacterSize(18);
    amtInput.text.setFillColor(sf::Color(44, 62, 80));
    amtInput.text.setPosition(1024 / 2 - 145, 108);
    amtInput.placeholder.setFont(font);
    amtInput.placeholder.setString("Amount (PKR)");
    amtInput.placeholder.setCharacterSize(18);
    amtInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    amtInput.placeholder.setPosition(1024 / 2 - 145, 108);
    amtInput.isActive = false;
    textInputs.push_back(amtInput);

    Button topBtn, cancelBtn;
    topBtn.shape.setSize(sf::Vector2f(120, 45));
    topBtn.shape.setPosition(1024 / 2 - 130, 170);
    topBtn.shape.setFillColor(sf::Color(46, 204, 113));
    topBtn.text.setFont(font);
    topBtn.text.setString("Top Up");
    topBtn.text.setCharacterSize(18);
    topBtn.text.setFillColor(sf::Color::White);
    topBtn.text.setPosition(1024 / 2 - 105, 182);
    topBtn.onClick = [this]() {
        try {
            double amt = my_atof(textInputs[0].content.c_str());
            if (amt <= 0) throw InvalidInputException("Invalid amount!");
            *currentPatient += amt;
            FileHandler::updatePatient(*currentPatient);
            showMessage("New balance: PKR " + to_string((int)currentPatient->getBalance()));
            setupPatientScreen();
        }
        catch (const HospitalException& e) {
            showMessage(e.what(), true);
        }
        };
    buttons.push_back(topBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 170);
    cancelBtn.shape.setFillColor(sf::Color(41, 128, 185));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Back");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 182);
    cancelBtn.onClick = [this]() { setupPatientScreen(); };
    buttons.push_back(cancelBtn);
}

// ============ DOCTOR FUNCTIONS ============

string SFMLUI::getCurrentDate() {
    time_t t = time(nullptr);
    char dateStr[50];
#ifdef _WIN32
    struct tm now;
    localtime_s(&now, &t);
    strftime(dateStr, sizeof(dateStr), "%d-%m-%Y", &now);
#else
    tm* now = localtime(&t);
    strftime(dateStr, sizeof(dateStr), "%d-%m-%Y", now);
#endif
    return string(dateStr);
}

void SFMLUI::viewTodayAppointments() {
    displayItems.clear();
    string today = getCurrentDate();
    displayItems.push_back("=== Today's Appointments (" + today + ") ===");
    displayItems.push_back("");
    for (int i = 0; i < appointments.size(); i++) {
        Appointment* a = (appointments.getAll() + i);
        if (a->getDoctorId() == currentDoctor->getId() && string(a->getDate()) == today) {
            stringstream ss;
            ss << "ID:" << a->getId() << " | Patient:" << getPatientName(a->getPatientId())
                << " | " << a->getTimeSlot() << " | " << a->getStatus();
            displayItems.push_back(ss.str());
        }
    }
    if (displayItems.size() == 2) displayItems.push_back("No appointments today");
}

void SFMLUI::markComplete() {
    buttons.clear();
    textInputs.clear();

    TextInput aptInput;
    aptInput.box.setSize(sf::Vector2f(300, 40));
    aptInput.box.setPosition(1024 / 2 - 150, 100);
    aptInput.box.setFillColor(sf::Color::White);
    aptInput.box.setOutlineThickness(1);
    aptInput.box.setOutlineColor(sf::Color::Black);
    aptInput.text.setFont(font);
    aptInput.text.setCharacterSize(18);
    aptInput.text.setFillColor(sf::Color(44, 62, 80));
    aptInput.text.setPosition(1024 / 2 - 145, 108);
    aptInput.placeholder.setFont(font);
    aptInput.placeholder.setString("Appointment ID");
    aptInput.placeholder.setCharacterSize(18);
    aptInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    aptInput.placeholder.setPosition(1024 / 2 - 145, 108);
    aptInput.isActive = false;
    textInputs.push_back(aptInput);

    Button completeBtn, cancelBtn;
    completeBtn.shape.setSize(sf::Vector2f(120, 45));
    completeBtn.shape.setPosition(1024 / 2 - 130, 170);
    completeBtn.shape.setFillColor(sf::Color(46, 204, 113));
    completeBtn.text.setFont(font);
    completeBtn.text.setString("Complete");
    completeBtn.text.setCharacterSize(18);
    completeBtn.text.setFillColor(sf::Color::White);
    completeBtn.text.setPosition(1024 / 2 - 105, 182);
    completeBtn.onClick = [this]() {
        try {
            int aid = my_atoi(textInputs[0].content.c_str());
            Appointment* a = appointments.find(aid);
            if (!a || a->getDoctorId() != currentDoctor->getId()) throw InvalidInputException("Invalid appointment!");
            if (my_strcmp(a->getStatus(), "pending") != 0) throw InvalidInputException("Only pending appointments can be completed!");
            a->setStatus("completed");
            FileHandler::updateAppointment(*a);
            showMessage("Appointment marked as completed!");
            setupDoctorScreen();
        }
        catch (const HospitalException& e) {
            showMessage(e.what(), true);
        }
        };
    buttons.push_back(completeBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 170);
    cancelBtn.shape.setFillColor(sf::Color(41, 128, 185));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Back");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 182);
    cancelBtn.onClick = [this]() { setupDoctorScreen(); };
    buttons.push_back(cancelBtn);
}

void SFMLUI::markNoShow() {
    buttons.clear();
    textInputs.clear();

    TextInput aptInput;
    aptInput.box.setSize(sf::Vector2f(300, 40));
    aptInput.box.setPosition(1024 / 2 - 150, 100);
    aptInput.box.setFillColor(sf::Color::White);
    aptInput.box.setOutlineThickness(1);
    aptInput.box.setOutlineColor(sf::Color::Black);
    aptInput.text.setFont(font);
    aptInput.text.setCharacterSize(18);
    aptInput.text.setFillColor(sf::Color(44, 62, 80));
    aptInput.text.setPosition(1024 / 2 - 145, 108);
    aptInput.placeholder.setFont(font);
    aptInput.placeholder.setString("Appointment ID");
    aptInput.placeholder.setCharacterSize(18);
    aptInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    aptInput.placeholder.setPosition(1024 / 2 - 145, 108);
    aptInput.isActive = false;
    textInputs.push_back(aptInput);

    Button noshowBtn, cancelBtn;
    noshowBtn.shape.setSize(sf::Vector2f(120, 45));
    noshowBtn.shape.setPosition(1024 / 2 - 130, 170);
    noshowBtn.shape.setFillColor(sf::Color(231, 76, 60));
    noshowBtn.text.setFont(font);
    noshowBtn.text.setString("No-Show");
    noshowBtn.text.setCharacterSize(18);
    noshowBtn.text.setFillColor(sf::Color::White);
    noshowBtn.text.setPosition(1024 / 2 - 105, 182);
    noshowBtn.onClick = [this]() {
        try {
            int aid = my_atoi(textInputs[0].content.c_str());
            Appointment* a = appointments.find(aid);
            if (!a || a->getDoctorId() != currentDoctor->getId()) throw InvalidInputException("Invalid appointment!");
            if (my_strcmp(a->getStatus(), "pending") != 0) throw InvalidInputException("Only pending appointments can be updated!");
            a->setStatus("no-show");
            FileHandler::updateAppointment(*a);
            showMessage("Appointment marked as no-show!");
            setupDoctorScreen();
        }
        catch (const HospitalException& e) {
            showMessage(e.what(), true);
        }
        };
    buttons.push_back(noshowBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 170);
    cancelBtn.shape.setFillColor(sf::Color(41, 128, 185));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Back");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 182);
    cancelBtn.onClick = [this]() { setupDoctorScreen(); };
    buttons.push_back(cancelBtn);
}

void SFMLUI::writePrescription() {
    buttons.clear();
    textInputs.clear();

    TextInput aptInput, medsInput, notesInput;

    aptInput.box.setSize(sf::Vector2f(300, 40));
    aptInput.box.setPosition(1024 / 2 - 150, 80);
    aptInput.box.setFillColor(sf::Color::White);
    aptInput.box.setOutlineThickness(1);
    aptInput.box.setOutlineColor(sf::Color::Black);
    aptInput.text.setFont(font);
    aptInput.text.setCharacterSize(18);
    aptInput.text.setFillColor(sf::Color(44, 62, 80));
    aptInput.text.setPosition(1024 / 2 - 145, 88);
    aptInput.placeholder.setFont(font);
    aptInput.placeholder.setString("Appointment ID");
    aptInput.placeholder.setCharacterSize(18);
    aptInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    aptInput.placeholder.setPosition(1024 / 2 - 145, 88);
    aptInput.isActive = false;
    textInputs.push_back(aptInput);

    medsInput.box.setSize(sf::Vector2f(400, 40));
    medsInput.box.setPosition(1024 / 2 - 200, 140);
    medsInput.box.setFillColor(sf::Color::White);
    medsInput.box.setOutlineThickness(1);
    medsInput.box.setOutlineColor(sf::Color::Black);
    medsInput.text.setFont(font);
    medsInput.text.setCharacterSize(18);
    medsInput.text.setFillColor(sf::Color(44, 62, 80));
    medsInput.text.setPosition(1024 / 2 - 195, 148);
    medsInput.placeholder.setFont(font);
    medsInput.placeholder.setString("Medicines");
    medsInput.placeholder.setCharacterSize(18);
    medsInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    medsInput.placeholder.setPosition(1024 / 2 - 195, 148);
    medsInput.isActive = false;
    textInputs.push_back(medsInput);

    notesInput.box.setSize(sf::Vector2f(400, 40));
    notesInput.box.setPosition(1024 / 2 - 200, 200);
    notesInput.box.setFillColor(sf::Color::White);
    notesInput.box.setOutlineThickness(1);
    notesInput.box.setOutlineColor(sf::Color::Black);
    notesInput.text.setFont(font);
    notesInput.text.setCharacterSize(18);
    notesInput.text.setFillColor(sf::Color(44, 62, 80));
    notesInput.text.setPosition(1024 / 2 - 195, 208);
    notesInput.placeholder.setFont(font);
    notesInput.placeholder.setString("Notes (optional)");
    notesInput.placeholder.setCharacterSize(18);
    notesInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    notesInput.placeholder.setPosition(1024 / 2 - 195, 208);
    notesInput.isActive = false;
    textInputs.push_back(notesInput);

    Button saveBtn, cancelBtn;
    saveBtn.shape.setSize(sf::Vector2f(120, 45));
    saveBtn.shape.setPosition(1024 / 2 - 130, 270);
    saveBtn.shape.setFillColor(sf::Color(46, 204, 113));
    saveBtn.text.setFont(font);
    saveBtn.text.setString("Save");
    saveBtn.text.setCharacterSize(18);
    saveBtn.text.setFillColor(sf::Color::White);
    saveBtn.text.setPosition(1024 / 2 - 105, 282);
    saveBtn.onClick = [this]() {
        try {
            int aid = my_atoi(textInputs[0].content.c_str());
            Appointment* a = appointments.find(aid);
            if (!a || a->getDoctorId() != currentDoctor->getId()) throw InvalidInputException("Invalid appointment!");
            if (my_strcmp(a->getStatus(), "completed") != 0) throw InvalidInputException("Appointment must be completed first!");

            int maxId = 0;
            for (int i = 0; i < prescriptions.size(); i++) {
                if ((*(prescriptions.getAll() + i)).getId() > maxId) maxId = (*(prescriptions.getAll() + i)).getId();
            }

            string today = getCurrentDate();
            Prescription p(maxId + 1, aid, a->getPatientId(), currentDoctor->getId(),
                today.c_str(), textInputs[1].content.c_str(), textInputs[2].content.c_str());
            prescriptions.add(p);
            FileHandler::appendPrescription(p);

            int maxBillId = 0;
            for (int i = 0; i < bills.size(); i++) {
                if ((*(bills.getAll() + i)).getId() > maxBillId) maxBillId = (*(bills.getAll() + i)).getId();
            }
            Bill b(maxBillId + 1, a->getPatientId(), aid, currentDoctor->getFee(), "unpaid", today.c_str());
            bills.add(b);
            FileHandler::appendBill(b);

            showMessage("Prescription saved! Bill: PKR " + to_string((int)currentDoctor->getFee()));
            setupDoctorScreen();
        }
        catch (const HospitalException& e) {
            showMessage(e.what(), true);
        }
        };
    buttons.push_back(saveBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 270);
    cancelBtn.shape.setFillColor(sf::Color(41, 128, 185));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Back");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 282);
    cancelBtn.onClick = [this]() { setupDoctorScreen(); };
    buttons.push_back(cancelBtn);
}

void SFMLUI::viewPatientHistory() {
    buttons.clear();
    textInputs.clear();
    displayItems.clear();

    TextInput pidInput;
    pidInput.box.setSize(sf::Vector2f(300, 40));
    pidInput.box.setPosition(1024 / 2 - 150, 100);
    pidInput.box.setFillColor(sf::Color::White);
    pidInput.box.setOutlineThickness(1);
    pidInput.box.setOutlineColor(sf::Color::Black);
    pidInput.text.setFont(font);
    pidInput.text.setCharacterSize(18);
    pidInput.text.setFillColor(sf::Color(44, 62, 80));
    pidInput.text.setPosition(1024 / 2 - 145, 108);
    pidInput.placeholder.setFont(font);
    pidInput.placeholder.setString("Patient ID");
    pidInput.placeholder.setCharacterSize(18);
    pidInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    pidInput.placeholder.setPosition(1024 / 2 - 145, 108);
    pidInput.isActive = false;
    textInputs.push_back(pidInput);

    Button viewBtn, cancelBtn;
    viewBtn.shape.setSize(sf::Vector2f(120, 45));
    viewBtn.shape.setPosition(1024 / 2 - 130, 170);
    viewBtn.shape.setFillColor(sf::Color(46, 204, 113));
    viewBtn.text.setFont(font);
    viewBtn.text.setString("View");
    viewBtn.text.setCharacterSize(18);
    viewBtn.text.setFillColor(sf::Color::White);
    viewBtn.text.setPosition(1024 / 2 - 105, 182);
    viewBtn.onClick = [this]() {
        int pid = my_atoi(textInputs[0].content.c_str());
        displayItems.clear();
        displayItems.push_back("=== Medical History for Patient " + to_string(pid) + " ===");
        displayItems.push_back("");
        for (int i = 0; i < prescriptions.size(); i++) {
            Prescription* p = (prescriptions.getAll() + i);
            if (p->getPatientId() == pid) {
                stringstream ss;
                ss << p->getDate() << " | Dr:" << getDoctorName(p->getDoctorId());
                displayItems.push_back(ss.str());
                displayItems.push_back("  Medicines: " + string(p->getMedicines()));
                if (strlen(p->getNotes()) > 0) {
                    displayItems.push_back("  Notes: " + string(p->getNotes()));
                }
                displayItems.push_back("---");
            }
        }
        if (displayItems.size() == 2) displayItems.push_back("No medical records found for this patient.");
        };
    buttons.push_back(viewBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 170);
    cancelBtn.shape.setFillColor(sf::Color(41, 128, 185));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Back");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 182);
    cancelBtn.onClick = [this]() { setupDoctorScreen(); };
    buttons.push_back(cancelBtn);
}

// ============ ADMIN FUNCTIONS ============

void SFMLUI::addDoctor() {
    buttons.clear();
    textInputs.clear();

    vector<string> placeholders = { "Name", "Specialization", "Contact (11 digits)", "Password (min 6)", "Consultation Fee" };
    for (int i = 0; i < 5; i++) {
        TextInput input;
        input.box.setSize(sf::Vector2f(350, 40));
        input.box.setPosition(1024 / 2 - 175, 70 + i * 55);
        input.box.setFillColor(sf::Color::White);
        input.box.setOutlineThickness(1);
        input.box.setOutlineColor(sf::Color::Black);
        input.text.setFont(font);
        input.text.setCharacterSize(16);
        input.text.setFillColor(sf::Color(44, 62, 80));
        input.text.setPosition(1024 / 2 - 170, 78 + i * 55);
        input.placeholder.setFont(font);
        input.placeholder.setString(placeholders[i]);
        input.placeholder.setCharacterSize(16);
        input.placeholder.setFillColor(sf::Color(150, 150, 150));
        input.placeholder.setPosition(1024 / 2 - 170, 78 + i * 55);
        input.isActive = false;
        textInputs.push_back(input);
    }

    Button addBtn, cancelBtn;
    addBtn.shape.setSize(sf::Vector2f(120, 45));
    addBtn.shape.setPosition(1024 / 2 - 130, 360);
    addBtn.shape.setFillColor(sf::Color(46, 204, 113));
    addBtn.text.setFont(font);
    addBtn.text.setString("Add");
    addBtn.text.setCharacterSize(18);
    addBtn.text.setFillColor(sf::Color::White);
    addBtn.text.setPosition(1024 / 2 - 105, 372);
    addBtn.onClick = [this]() {
        try {
            string name = textInputs[0].content;
            string spec = textInputs[1].content;
            string contact = textInputs[2].content;
            string pass = textInputs[3].content;
            double fee = my_atof(textInputs[4].content.c_str());

            if (name.empty() || spec.empty()) throw InvalidInputException("Name and specialization required!");
            if (!Validator::isValidContact(contact.c_str())) throw InvalidInputException("Invalid contact! Must be 11 digits.");
            if (!Validator::isValidPassword(pass.c_str())) throw InvalidInputException("Password must be at least 6 characters!");
            if (fee <= 0) throw InvalidInputException("Invalid fee amount!");

            int maxId = 0;
            for (int i = 0; i < doctors.size(); i++) {
                if ((*(doctors.getAll() + i)).getId() > maxId) maxId = (*(doctors.getAll() + i)).getId();
            }

            Doctor newDoc(maxId + 1, name.c_str(), spec.c_str(), contact.c_str(), pass.c_str(), fee);
            doctors.add(newDoc);
            FileHandler::appendDoctor(newDoc);
            showMessage("Doctor added successfully! ID: " + to_string(maxId + 1));
            setupAdminScreen();
        }
        catch (const HospitalException& e) {
            showMessage(e.what(), true);
        }
        };
    buttons.push_back(addBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 360);
    cancelBtn.shape.setFillColor(sf::Color(231, 76, 60));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Cancel");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 372);
    cancelBtn.onClick = [this]() { setupAdminScreen(); };
    buttons.push_back(cancelBtn);
}

void SFMLUI::removeDoctor() {
    displayItems.clear();
    displayItems.push_back("=== Doctors List ===");
    displayItems.push_back("");
    for (int i = 0; i < doctors.size(); i++) {
        Doctor* d = (doctors.getAll() + i);
        stringstream ss;
        ss << "ID: " << d->getId() << " | " << d->getName() << " | " << d->getSpecialization() << " | Fee: PKR " << (int)d->getFee();
        displayItems.push_back(ss.str());
    }

    textInputs.clear();
    buttons.clear();

    TextInput didInput;
    didInput.box.setSize(sf::Vector2f(300, 40));
    didInput.box.setPosition(1024 / 2 - 150, 500);
    didInput.box.setFillColor(sf::Color::White);
    didInput.box.setOutlineThickness(1);
    didInput.box.setOutlineColor(sf::Color::Black);
    didInput.text.setFont(font);
    didInput.text.setCharacterSize(18);
    didInput.text.setFillColor(sf::Color(44, 62, 80));
    didInput.text.setPosition(1024 / 2 - 145, 508);
    didInput.placeholder.setFont(font);
    didInput.placeholder.setString("Doctor ID to remove");
    didInput.placeholder.setCharacterSize(18);
    didInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    didInput.placeholder.setPosition(1024 / 2 - 145, 508);
    didInput.isActive = false;
    textInputs.push_back(didInput);

    Button removeBtn, cancelBtn;
    removeBtn.shape.setSize(sf::Vector2f(120, 45));
    removeBtn.shape.setPosition(1024 / 2 - 130, 570);
    removeBtn.shape.setFillColor(sf::Color(231, 76, 60));
    removeBtn.text.setFont(font);
    removeBtn.text.setString("Remove");
    removeBtn.text.setCharacterSize(18);
    removeBtn.text.setFillColor(sf::Color::White);
    removeBtn.text.setPosition(1024 / 2 - 105, 582);
    removeBtn.onClick = [this]() {
        int did = my_atoi(textInputs[0].content.c_str());
        bool hasPending = false;
        for (int i = 0; i < appointments.size(); i++) {
            Appointment* a = (appointments.getAll() + i);
            if (a->getDoctorId() == did && my_strcmp(a->getStatus(), "pending") == 0) {
                hasPending = true;
                break;
            }
        }
        if (hasPending) {
            showMessage("Cannot remove doctor with pending appointments!", true);
        }
        else {
            doctors.remove(did);
            FileHandler::deleteById("doctors.txt", did);
            showMessage("Doctor removed successfully!");
            setupAdminScreen();
        }
        };
    buttons.push_back(removeBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 570);
    cancelBtn.shape.setFillColor(sf::Color(41, 128, 185));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Back");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 582);
    cancelBtn.onClick = [this]() { setupAdminScreen(); };
    buttons.push_back(cancelBtn);
}

void SFMLUI::viewAllAppointments() {
    displayItems.clear();
    displayItems.push_back("=== All Appointments (Sorted by Date) ===");
    displayItems.push_back("");

    if (appointments.size() == 0) {
        displayItems.push_back("No appointments found.");
        return;
    }

    Appointment* arr = new Appointment[appointments.size()];
    for (int i = 0; i < appointments.size(); i++) *(arr + i) = *(appointments.getAll() + i);

    for (int i = 0; i < appointments.size() - 1; i++) {
        for (int j = 0; j < appointments.size() - i - 1; j++) {
            if (compareDates((*(arr + j)).getDate(), (*(arr + j + 1)).getDate())) {
                Appointment temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                *(arr + j + 1) = temp;
            }
        }
    }

    for (int i = 0; i < appointments.size(); i++) {
        Appointment a = *(arr + i);
        stringstream ss;
        ss << a.getId() << " | Patient: " << getPatientName(a.getPatientId())
            << " | Doctor: " << getDoctorName(a.getDoctorId())
            << " | " << a.getDate() << " " << a.getTimeSlot() << " | " << a.getStatus();
        displayItems.push_back(ss.str());
    }
    delete[] arr;
}

void SFMLUI::dischargePatient() {
    buttons.clear();
    textInputs.clear();
    displayItems.clear();

    displayItems.push_back("=== Patient Discharge ===");
    displayItems.push_back("");
    displayItems.push_back("Note: Patient must have no unpaid bills or pending appointments.");
    displayItems.push_back("");

    TextInput pidInput;
    pidInput.box.setSize(sf::Vector2f(300, 40));
    pidInput.box.setPosition(1024 / 2 - 150, 300);
    pidInput.box.setFillColor(sf::Color::White);
    pidInput.box.setOutlineThickness(1);
    pidInput.box.setOutlineColor(sf::Color::Black);
    pidInput.text.setFont(font);
    pidInput.text.setCharacterSize(18);
    pidInput.text.setFillColor(sf::Color(44, 62, 80));
    pidInput.text.setPosition(1024 / 2 - 145, 308);
    pidInput.placeholder.setFont(font);
    pidInput.placeholder.setString("Patient ID");
    pidInput.placeholder.setCharacterSize(18);
    pidInput.placeholder.setFillColor(sf::Color(150, 150, 150));
    pidInput.placeholder.setPosition(1024 / 2 - 145, 308);
    pidInput.isActive = false;
    textInputs.push_back(pidInput);

    Button dischargeBtn, cancelBtn;
    dischargeBtn.shape.setSize(sf::Vector2f(120, 45));
    dischargeBtn.shape.setPosition(1024 / 2 - 130, 370);
    dischargeBtn.shape.setFillColor(sf::Color(231, 76, 60));
    dischargeBtn.text.setFont(font);
    dischargeBtn.text.setString("Discharge");
    dischargeBtn.text.setCharacterSize(18);
    dischargeBtn.text.setFillColor(sf::Color::White);
    dischargeBtn.text.setPosition(1024 / 2 - 105, 382);
    dischargeBtn.onClick = [this]() {
        try {
            int pid = my_atoi(textInputs[0].content.c_str());
            if (!patients.find(pid)) throw InvalidInputException("Patient not found!");

            for (int i = 0; i < bills.size(); i++) {
                Bill* b = (bills.getAll() + i);
                if (b->getPatientId() == pid && my_strcmp(b->getStatus(), "unpaid") == 0) {
                    throw InvalidInputException("Patient has unpaid bills!");
                }
            }
            for (int i = 0; i < appointments.size(); i++) {
                Appointment* a = (appointments.getAll() + i);
                if (a->getPatientId() == pid && my_strcmp(a->getStatus(), "pending") == 0) {
                    throw InvalidInputException("Patient has pending appointments!");
                }
            }

            FileHandler::dischargePatient(pid, patients, appointments, bills, prescriptions);
            showMessage("Patient discharged successfully!");
            setupAdminScreen();
        }
        catch (const HospitalException& e) {
            showMessage(e.what(), true);
        }
        };
    buttons.push_back(dischargeBtn);

    cancelBtn.shape.setSize(sf::Vector2f(120, 45));
    cancelBtn.shape.setPosition(1024 / 2 + 10, 370);
    cancelBtn.shape.setFillColor(sf::Color(41, 128, 185));
    cancelBtn.text.setFont(font);
    cancelBtn.text.setString("Back");
    cancelBtn.text.setCharacterSize(18);
    cancelBtn.text.setFillColor(sf::Color::White);
    cancelBtn.text.setPosition(1024 / 2 + 35, 382);
    cancelBtn.onClick = [this]() { setupAdminScreen(); };
    buttons.push_back(cancelBtn);
}

// Helper functions
string SFMLUI::getPatientName(int id) {
    Patient* p = patients.find(id);
    return p ? string(p->getName()) : "Unknown";
}

string SFMLUI::getDoctorName(int id) {
    Doctor* d = doctors.find(id);
    return d ? string(d->getName()) : "Unknown";
}

void SFMLUI::refreshDisplayList() {}