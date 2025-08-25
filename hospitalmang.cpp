#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <algorithm>
using namespace std;
class Patient {
public:
    int id;
    string name;
    string medicalHistory;
    string treatmentPlan;
    string dischargeSummary;
    Patient() : id(0), name(""), medicalHistory(""), treatmentPlan(""), dischargeSummary("") {}
    Patient(int id, string name) : id(id), name(name) {}
};

class Appointment {
public:
    int patientId;
    int doctorId;
    string date;
    string time;
    Appointment() 
        : patientId(0), doctorId(0), date(""), time("") {}
    Appointment(int patientId, int doctorId, string date, string time)
        : patientId(patientId), doctorId(doctorId), date(date), time(time) {}
};

class Staff {
public:
    int id;
    string name;
    string role;
    string schedule;
    Staff() : id(0), name(""), role(""), schedule("") {}
    Staff(int id, string name, string role)
        : id(id), name(name), role(role) {}
};

class HospitalManagementSystem {
private:
    unordered_map<int, Patient> patients;
    unordered_map<int, Staff> staff;
    vector<Appointment> appointments;
    int patientCounter = 1;
    int staffCounter = 1;

    // File names for each module
    const string patientFile = "patients.txt";
    const string staffFile = "staff.txt";
    const string appointmentFile = "appointments.txt";

public:
    HospitalManagementSystem() {
        loadPatients();
        loadStaff();
        loadAppointments();
    }

    ~HospitalManagementSystem() {
        savePatients();
        saveStaff();
        saveAppointments();
    }

    // Load and save functions for each module
    void loadPatients() {
        ifstream file(patientFile);
        if (file) {
            string line;
            while (getline(file, line)) {
                istringstream iss(line);
                int id;
                string name, medicalHistory, treatmentPlan, dischargeSummary;
                if (iss >> id && getline(iss, name, ',') && getline(iss, medicalHistory, ',') &&
                    getline(iss, treatmentPlan, ',') && getline(iss, dischargeSummary)) {
                    Patient patient(id, name);
                    patient.medicalHistory = medicalHistory;
                    patient.treatmentPlan = treatmentPlan;
                    patient.dischargeSummary = dischargeSummary;
                    patients[id] = patient;
                    patientCounter = max(patientCounter, id + 1);
                }
            }
            file.close();
        }
    }

    void savePatients() {
        ofstream file(patientFile);
        for (const auto& [id, patient] : patients) {
            file << patient.id << "," << patient.name << "," << patient.medicalHistory << ","
                 << patient.treatmentPlan << "," << patient.dischargeSummary << "\n";
        }
        file.close();
    }

    void loadStaff() {
        ifstream file(staffFile);
        if (file) {
            string line;
            while (getline(file, line)) {
                istringstream iss(line);
                int id;
                string name, role, schedule;
                if (iss >> id && getline(iss, name, ',') && getline(iss, role, ',') &&
                    getline(iss, schedule)) {
                    Staff newStaff(id, name, role);
                    newStaff.schedule = schedule;
                    staff[id] = newStaff;
                    staffCounter = max(staffCounter, id + 1);
                }
            }
            file.close();
        }
    }

    void saveStaff() {
        ofstream file(staffFile);
        for (const auto& [id, staffMember] : staff) {
            file << staffMember.id << "," << staffMember.name << "," << staffMember.role << ","
                 << staffMember.schedule << "\n";
        }
        file.close();
    }

    void loadAppointments() {
        ifstream file(appointmentFile);
        if (file) {
            string line;
            while (getline(file, line)) {
                istringstream iss(line);
                int patientId, doctorId;
                string date, time;
                if (iss >> patientId >> doctorId >> date >> time) {
                    appointments.emplace_back(patientId, doctorId, date, time);
                }
            }
            file.close();
        }
    }

    void saveAppointments() {
        ofstream file(appointmentFile);
        for (const auto& appt : appointments) {
            file << appt.patientId << "," << appt.doctorId << "," << appt.date << "," << appt.time << "\n";
        }
        file.close();
    }

    // Patient Management Module
    void addPatient(const string& name, const string& medicalHistory) {
        Patient patient(patientCounter++, name);
        patient.medicalHistory = medicalHistory;
        patients[patient.id] = patient;
        savePatients();
        cout << "Patient added with ID: " << patient.id << "\n";
    }

    void updatePatient(int id, const string& treatmentPlan, const string& dischargeSummary) {
        if (patients.find(id) != patients.end()) {
            patients[id].treatmentPlan = treatmentPlan;
            patients[id].dischargeSummary = dischargeSummary;
            savePatients();
            cout << "Patient updated.\n";
        } else {
            cout << "Patient not found.\n";
        }
    }

    void deletePatient(int id) {
        if (patients.erase(id)) {
            savePatients();
            cout << "Patient deleted.\n";
        } else {
            cout << "Patient not found.\n";
        }
    }

    // Appointment Scheduling Module
    void scheduleAppointment(int patientId, int doctorId, const string& date, const string& time) {
        if (patients.find(patientId) == patients.end() || staff.find(doctorId) == staff.end()) {
            cout << "Invalid patient or doctor ID.\n";
            return;
        }
        appointments.emplace_back(patientId, doctorId, date, time);
        saveAppointments();
        cout << "Appointment scheduled.\n";
    }

    void viewAppointments(int doctorId) {
        cout << "Appointments for Doctor ID " << doctorId << ":\n";
        for (const auto& appt : appointments) {
            if (appt.doctorId == doctorId) {
                cout << "Patient ID: " << appt.patientId << ", Date: " << appt.date
                          << ", Time: " << appt.time << "\n";
            }
        }
    }

    void cancelAppointment(int patientId, const string& date) {
        auto it = remove_if(appointments.begin(), appointments.end(),
                                 [patientId, date](const Appointment& appt) {
                                     return appt.patientId == patientId && appt.date == date;
                                 });
        if (it != appointments.end()) {
            appointments.erase(it, appointments.end());
            saveAppointments();
            cout << "Appointment cancelled.\n";
        } else {
            cout << "No appointment found to cancel.\n";
        }
    }

    // Staff Management Module
    void addStaff(const string& name, const string& role) {
        Staff newStaff(staffCounter++, name, role);
        staff[newStaff.id] = newStaff;
        saveStaff();
        cout << "Staff added with ID: " << newStaff.id << "\n";
    }

    void updateStaffSchedule(int id, const string& schedule) {
        if (staff.find(id) != staff.end()) {
            staff[id].schedule = schedule;
            saveStaff();
            cout << "Staff schedule updated.\n";
        } else {
            cout << "Staff not found.\n";
        }
    }

    void deleteStaff(int id) {
        if (staff.erase(id)) {
            saveStaff();
            cout << "Staff deleted.\n";
        } else {
            cout << "Staff not found.\n";
        }
    }

    // Reports and Analytics Module
    void generatePatientReport() {
        cout << "Patient Report:\n";
        for (const auto& [id, patient] : patients) {
            cout << "ID: " << id << ", Name: " << patient.name 
                      << ", Medical History: " << patient.medicalHistory 
                      << ", Treatment Plan: " << patient.treatmentPlan 
                      << ", Discharge Summary: " << patient.dischargeSummary << "\n";
        }
    }

     void generateStaffReport() {
        cout << "Staff Report:\n";
        for (const auto& [id, staffMember] : staff) {
            cout << "ID: " << id << ", Name: " << staffMember.name;
                      << ", Role: " << staffMember.role;
                      << ", Schedule: " << staffMember.schedule << "\n";
        }
    }
};

int main() {
    HospitalManagementSystem hms;

    int choice;
    while (true) {
        cout << "\n--- Hospital Management System ---\n";
        cout << "1. Add Patient\n";
        cout << "2. Update Patient\n";
        cout << "3. Delete Patient\n";
        cout << "4. Add Staff\n";
        cout << "5. Update Staff Schedule\n";
        cout << "6. Delete Staff\n";
        cout << "7. Schedule Appointment\n";
        cout << "8. View Appointments\n";
        cout << "9. Generate Patient Report\n";
        cout << "10. Generate Staff Report\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string name, medicalHistory;
                cout << "Enter patient name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter medical history: ";
                getline(cin, medicalHistory);
                hms.addPatient(name, medicalHistory);
                break;
            }
            case 2: {
                int id;
                string treatmentPlan, dischargeSummary;
                cout << "Enter patient ID to update: ";
                cin >> id;
                cout << "Enter treatment plan: ";
                cin.ignore();
                getline(cin, treatmentPlan);
                cout << "Enter discharge summary: ";
                getline(cin, dischargeSummary);
                hms.updatePatient(id, treatmentPlan, dischargeSummary);
                break;
            }
            case 3: {
                int id;
                cout << "Enter patient ID to delete: ";
                cin >> id;
                hms.deletePatient(id);
                break;
            }
            case 4: {
                string name, role;
                cout << "Enter staff name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter staff role: ";
                getline(cin, role);
                hms.addStaff(name, role);
                break;
            }
            case 5: {
                int id;
                string schedule;
                cout << "Enter staff ID to update: ";
                cin >> id;
                cout << "Enter new schedule: ";
                cin.ignore();
                getline(cin, schedule);
                hms.updateStaffSchedule(id, schedule);
                break;
            }
            case 6: {
                int id;
                cout << "Enter staff ID to delete: ";
                cin >> id;
                hms.deleteStaff(id);
                break;
            }
            case 7: {
                int patientId, doctorId;
                string date, time;
                cout << "Enter patient ID: ";
                cin >> patientId;
                cout << "Enter doctor ID: ";
                cin >> doctorId;
                cout << "Enter appointment date (YYYY-MM-DD): ";
                cin >> date;
                cout << "Enter appointment time (HH:MM): ";
                cin >> time;
                hms.scheduleAppointment(patientId, doctorId, date, time);
                break;
            }
            case 8: {
                int doctorId;
                cout << "Enter doctor ID to view appointments: ";
                cin >> doctorId;
                hms.viewAppointments(doctorId);
                break;
            }
            case 9: {
                hms.generatePatientReport();
                break;
            }
            case 10: {
                hms.generateStaffReport();
                break;
            }
            case 0:
                cout << "Exiting system...\n";
                return 0;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}

