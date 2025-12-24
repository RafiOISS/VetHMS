#ifndef VETHMS_H
#define VETHMS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Color definitions using ANSI escape codes
#define COLOR_RESET "\x1B[0m"
#define COLOR_RED "\x1B[31m"
#define COLOR_GREEN "\x1B[32m"
#define COLOR_YELLOW "\x1B[33m"
#define COLOR_BLUE "\x1B[34m"
#define COLOR_MAGENTA "\x1B[35m"
#define COLOR_CYAN "\x1B[36m"
#define COLOR_WHITE "\x1B[37m"
#define COLOR_BLACK "\x1B[30m"

#define COLOR_BRIGHT_RED "\x1B[91m"
#define COLOR_BRIGHT_GREEN "\x1B[92m"
#define COLOR_BRIGHT_YELLOW "\x1B[93m"
#define COLOR_BRIGHT_BLUE "\x1B[94m"
#define COLOR_BRIGHT_MAGENTA "\x1B[95m"
#define COLOR_BRIGHT_CYAN "\x1B[96m"
#define COLOR_BRIGHT_BLACK  "\x1B[90m"

#define BG_BLACK "\x1B[40m"
#define BG_WHITE "\x1B[47m"
#define BG_BLUE "\x1B[44m"
#define BG_BRIGHT_WHITE "\x1B[107m"
#define BG_RESET "\x1B[49m"

// Text style
#define STYLE_BOLD "\x1B[1m"
#define STYLE_UNDERLINE "\x1B[4m"
#define STYLE_RESET "\x1B[0m"

// Maximum array sizes
#define MAX_USERS 100
#define MAX_DOCTORS 50
#define MAX_APPOINTMENTS 500
#define MAX_DIAGNOSES 500
#define MAX_SCHEDULE 1000
#define MAX_TRANSACTIONS 1000

// Data Structures
typedef struct {
    char userID[20];
    char username[50];
    char password[50];
    char userType[10]; // ADMIN, OWNER, DOCTOR
    float walletBalance;
} User;

typedef struct {
    char doctorID[20];
    char name[100];
    char specialization[50];
    int isActive;
} Doctor;

typedef struct {
    char appointmentID[20];
    char ownerID[20];
    char doctorID[20];
    char petName[50];
    char date[11]; // YYYY-MM-DD
    char timeSlot[6]; // HH:MM
    char symptoms[500];
    char status[20]; // PENDING, DIAGNOSED, PAID
} Appointment;

typedef struct {
    char diagnosisID[20];
    char appointmentID[20];
    char doctorID[20];
    char report[1000];
    float fee;
    int isUnlocked;
} Diagnosis;

typedef struct {
    char doctorID[20];
    char date[11];
    char timeSlot[6];
    int isBooked;
} Schedule;

typedef struct {
    char transactionID[20];
    char ownerID[20];
    char doctorID[20];
    float amount;
    float commission;
    char date[11];
    char type[20];
} Transaction;

typedef struct {
    float minFee;
    float maxFee;
    float commissionRate;
    float totalEarnings;
    char adminPassword[50];
} HospitalSettings;

// Global data arrays
extern User users[MAX_USERS];
extern Doctor doctors[MAX_DOCTORS];
extern Appointment appointments[MAX_APPOINTMENTS];
extern Diagnosis diagnoses[MAX_DIAGNOSES];
extern Schedule schedules[MAX_SCHEDULE];
extern Transaction transactions[MAX_TRANSACTIONS];
extern HospitalSettings settings;

extern int userCount;
extern int doctorCount;
extern int appointmentCount;
extern int diagnosisCount;
extern int scheduleCount;
extern int transactionCount;

// Utility Functions
void clearScreen();
void pauseScreen();
void printHeader(char* breadcrumb);
void getCurrentDate(char* output);
int generateUserID(char* prefix, char* output);
int generateAppointmentID(char* output);
int generateDiagnosisID(char* output);
int generateTransactionID(char* output);
void clearInputBuffer();
void trimNewline(char* str);

// File I/O Functions
void loadAllData();
void saveAllData();
void loadUsers();
void saveUsers();
void loadDoctors();
void saveDoctors();
void loadAppointments();
void saveAppointments();
void loadDiagnoses();
void saveDiagnoses();
void loadSchedule();
void saveSchedule();
void loadTransactions();
void saveTransactions();
void loadSettings();
void saveSettings();

// Authentication Functions
void smartLogin();
int adminLogin();
User* userLogin(char* username, char* password);
void registerUser(char* userType);
void forgotPassword();
void registrationMenu();

// Admin Functions
void adminDashboard();
void manageUsers();
void viewAllUsers();
void editUser();
void deleteUser();
void addDoctor();
void viewDoctors();
void editDoctor();
void deactivateDoctor();
void deleteDoctor();
void manageAppointments();
void viewAllAppointments();
void editAppointment();
void deleteAppointment();
void manageDiagnoses();
void viewAllDiagnoses();
void editDiagnosis();
void deleteDiagnosis();
void manageSchedules();
void viewAllSchedules();
void deleteSchedule();
void manageTransactions();
void viewAllTransactions();
void deleteTransaction();
void viewHospitalEarnings();
void viewTransactionHistory();
void systemSettings();

// Doctor Functions
void doctorDashboard(User* doctor);
void viewAppointmentQueue(char* doctorID);
void readSymptoms(char* doctorID);
void writeDiagnosisReport(char* doctorID);
void viewDoctorEarnings(char* doctorID);
void manageDoctorSchedule(char* doctorID);
void addScheduleSlots(char* doctorID);
void viewMySchedule(char* doctorID);

// Pet Owner Functions
void petOwnerDashboard(User* owner);
void bookAppointment(char* ownerID);
void viewMyAppointments(char* ownerID);
void unlockDiagnosisReport(char* ownerID);
void rechargeWallet(char* ownerID);
void viewMyTransactions(char* ownerID);

// Calendar/Scheduling Functions
void displayCalendar(int year, int month);
void viewAvailableSlots(char* doctorID, char* date);
int isSlotAvailable(char* doctorID, char* date, char* timeSlot);
void bookSlot(char* doctorID, char* date, char* timeSlot);
int isValidDate(char* date);
int compareDates(char* date1, char* date2);

// Payment Functions
int validateFee(float fee);
void processPayment(char* ownerID, char* doctorID, float amount);
float calculateCommission(float amount);

// Helper Functions
User* findUserByID(char* userID);
Doctor* findDoctorByID(char* doctorID);
Appointment* findAppointmentByID(char* appointmentID);
Diagnosis* findDiagnosisByAppointmentID(char* appointmentID);
int getDaysInMonth(int month, int year);
int isLeapYear(int year);

#endif
