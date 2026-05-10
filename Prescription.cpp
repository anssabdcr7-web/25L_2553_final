////////// Prescription.cpp (updated) //////////
#include "Prescription.h"
#include "Utils.h"

Prescription::Prescription()
    : prescriptionId(0), appointmentId(0), patientId(0), doctorId(0), date(nullptr), medicines(nullptr), notes(nullptr) {
}

Prescription::Prescription(int pid, int aid, int patid, int did, const char* date,
    const char* meds, const char* notes)
    : prescriptionId(pid), appointmentId(aid), patientId(patid), doctorId(did)
{
    this->date = my_strdup(date);
    this->medicines = my_strdup(meds);
    this->notes = my_strdup(notes);
}

Prescription::Prescription(const Prescription& other)
    : prescriptionId(other.prescriptionId), appointmentId(other.appointmentId),
    patientId(other.patientId), doctorId(other.doctorId)
{
    this->date = my_strdup(other.date);
    this->medicines = my_strdup(other.medicines);
    this->notes = my_strdup(other.notes);
}

Prescription& Prescription::operator=(const Prescription& other)
{
    if (this != &other)
    {
        prescriptionId = other.prescriptionId;
        appointmentId = other.appointmentId;
        patientId = other.patientId;
        doctorId = other.doctorId;

        delete[] date;
        delete[] medicines;
        delete[] notes;

        date = my_strdup(other.date);
        medicines = my_strdup(other.medicines);
        notes = my_strdup(other.notes);
    }
    return *this;
}

Prescription::~Prescription()
{
    delete[] date;
    delete[] medicines;
    delete[] notes;
}

int Prescription::getAppointmentId() const { return appointmentId; }
int Prescription::getId() const { return prescriptionId; }
int Prescription::getPatientId() const { return patientId; }
int Prescription::getDoctorId() const { return doctorId; }
const char* Prescription::getDate() const { return date; }
const char* Prescription::getMedicines() const { return medicines ? medicines : ""; }
const char* Prescription::getNotes() const { return notes ? notes : ""; }

char* Prescription::toFileString() const
{
    char* buffer = new char[1000];
    buffer[0] = '\0';

    char temp[50];
    my_itoa(prescriptionId, temp);
    my_strconcat(buffer, temp);
    my_strconcat(buffer, ",");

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

    my_strconcat(buffer, medicines ? medicines : "");
    my_strconcat(buffer, ",");

    my_strconcat(buffer, notes ? notes : "");

    return buffer;
}

void Prescription::display() const
{
    cout << "Prescription ID: " << prescriptionId
        << " | Apt ID: " << appointmentId
        << " | Patient ID: " << patientId
        << " | Doctor ID: " << doctorId
        << " | Date: " << (date ? date : "N/A") << endl
        << "Medicines: " << (medicines ? medicines : "N/A") << endl
        << "Notes: " << (notes ? notes : "N/A") << endl;
}