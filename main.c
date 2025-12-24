#include "vethms.h"

// Global data arrays
User users[MAX_USERS];
Doctor doctors[MAX_DOCTORS];
Appointment appointments[MAX_APPOINTMENTS];
Diagnosis diagnoses[MAX_DIAGNOSES];
Schedule schedules[MAX_SCHEDULE];
Transaction transactions[MAX_TRANSACTIONS];
HospitalSettings settings;

int userCount = 0;
int doctorCount = 0;
int appointmentCount = 0;
int diagnosisCount = 0;
int scheduleCount = 0;
int transactionCount = 0;

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

void clearScreen() {
    system("cls");
}

void pauseScreen() {
    printf("\n");
    system("pause");
}

void printHeader(char* breadcrumb) {
    printf(COLOR_BRIGHT_CYAN "========================================================\n");
    printf("  Veterinary Hospital Management System (VetHMS)\n");
    printf("========================================================" COLOR_RESET "\n");
    printf(BG_BRIGHT_WHITE  "" COLOR_BLACK "Navigation: %s"  STYLE_RESET "" COLOR_RESET "\n", breadcrumb);
    printf(COLOR_CYAN "--------------------------------------------------------" COLOR_RESET "\n\n");
}

void getCurrentDate(char* output) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(output, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void trimNewline(char* str) {
    str[strcspn(str, "\n")] = 0;
}

int generateUserID(char* prefix, char* output) {
    int maxNum = 0;
    for (int i = 0; i < userCount; i++) {
        if (strncmp(users[i].userID, prefix, strlen(prefix)) == 0) {
            int num = atoi(users[i].userID + strlen(prefix));
            if (num > maxNum) maxNum = num;
        }
    }
    sprintf(output, "%s%03d", prefix, maxNum + 1);
    return maxNum + 1;
}

int generateAppointmentID(char* output) {
    int maxNum = 0;
    for (int i = 0; i < appointmentCount; i++) {
        int num = atoi(appointments[i].appointmentID + 1);
        if (num > maxNum) maxNum = num;
    }
    sprintf(output, "A%03d", maxNum + 1);
    return maxNum + 1;
}

int generateDiagnosisID(char* output) {
    int maxNum = 0;
    for (int i = 0; i < diagnosisCount; i++) {
        int num = atoi(diagnoses[i].diagnosisID + 2);
        if (num > maxNum) maxNum = num;
    }
    sprintf(output, "DR%03d", maxNum + 1);
    return maxNum + 1;
}

int generateTransactionID(char* output) {
    int maxNum = 0;
    for (int i = 0; i < transactionCount; i++) {
        int num = atoi(transactions[i].transactionID + 1);
        if (num > maxNum) maxNum = num;
    }
    sprintf(output, "T%03d", maxNum + 1);
    return maxNum + 1;
}

// ============================================================================
// FILE I/O FUNCTIONS
// ============================================================================

void loadUsers() {
    FILE* file = fopen("data/users.txt", "r");
    if (file == NULL) {
        userCount = 0;
        return;
    }
    
    char line[500];
    userCount = 0;
    
    while (fgets(line, sizeof(line), file) && userCount < MAX_USERS) {
        char* token = strtok(line, "|");
        if (token == NULL) continue;
        strcpy(users[userCount].userID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(users[userCount].username, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(users[userCount].password, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(users[userCount].userType, token);
        
        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        users[userCount].walletBalance = atof(token);
        
        userCount++;
    }
    
    fclose(file);
}

void saveUsers() {
    FILE* file = fopen("data/users.txt", "w");
    if (file == NULL) {
        printf(COLOR_BRIGHT_RED "Error saving users!\n" COLOR_RESET);
        return;
    }
    
    for (int i = 0; i < userCount; i++) {
        fprintf(file, "%s|%s|%s|%s|%.2f\n",
                users[i].userID,
                users[i].username,
                users[i].password,
                users[i].userType,
                users[i].walletBalance);
    }
    
    fclose(file);
}

void loadDoctors() {
    FILE* file = fopen("data/doctors.txt", "r");
    if (file == NULL) {
        doctorCount = 0;
        return;
    }
    
    char line[500];
    doctorCount = 0;
    
    while (fgets(line, sizeof(line), file) && doctorCount < MAX_DOCTORS) {
        char* token = strtok(line, "|");
        if (token == NULL) continue;
        strcpy(doctors[doctorCount].doctorID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(doctors[doctorCount].name, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(doctors[doctorCount].specialization, token);
        
        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        doctors[doctorCount].isActive = atoi(token);
        
        doctorCount++;
    }
    
    fclose(file);
}

void saveDoctors() {
    FILE* file = fopen("data/doctors.txt", "w");
    if (file == NULL) {
        printf(COLOR_BRIGHT_RED "Error saving doctors!\n" COLOR_RESET);
        return;
    }
    
    for (int i = 0; i < doctorCount; i++) {
        fprintf(file, "%s|%s|%s|%d\n",
                doctors[i].doctorID,
                doctors[i].name,
                doctors[i].specialization,
                doctors[i].isActive);
    }
    
    fclose(file);
}

void loadAppointments() {
    FILE* file = fopen("data/appointments.txt", "r");
    if (file == NULL) {
        appointmentCount = 0;
        return;
    }
    
    char line[1000];
    appointmentCount = 0;
    
    while (fgets(line, sizeof(line), file) && appointmentCount < MAX_APPOINTMENTS) {
        char* token = strtok(line, "|");
        if (token == NULL) continue;
        strcpy(appointments[appointmentCount].appointmentID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(appointments[appointmentCount].ownerID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(appointments[appointmentCount].doctorID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(appointments[appointmentCount].petName, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(appointments[appointmentCount].date, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(appointments[appointmentCount].timeSlot, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(appointments[appointmentCount].symptoms, token);
        
        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        strcpy(appointments[appointmentCount].status, token);
        
        appointmentCount++;
    }
    
    fclose(file);
}

void saveAppointments() {
    FILE* file = fopen("data/appointments.txt", "w");
    if (file == NULL) {
        printf(COLOR_BRIGHT_RED "Error saving appointments!\n" COLOR_RESET);
        return;
    }
    
    for (int i = 0; i < appointmentCount; i++) {
        fprintf(file, "%s|%s|%s|%s|%s|%s|%s|%s\n",
                appointments[i].appointmentID,
                appointments[i].ownerID,
                appointments[i].doctorID,
                appointments[i].petName,
                appointments[i].date,
                appointments[i].timeSlot,
                appointments[i].symptoms,
                appointments[i].status);
    }
    
    fclose(file);
}

void loadDiagnoses() {
    FILE* file = fopen("data/diagnoses.txt", "r");
    if (file == NULL) {
        diagnosisCount = 0;
        return;
    }
    
    char line[2000];
    diagnosisCount = 0;
    
    while (fgets(line, sizeof(line), file) && diagnosisCount < MAX_DIAGNOSES) {
        char* token = strtok(line, "|");
        if (token == NULL) continue;
        strcpy(diagnoses[diagnosisCount].diagnosisID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(diagnoses[diagnosisCount].appointmentID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(diagnoses[diagnosisCount].doctorID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(diagnoses[diagnosisCount].report, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        diagnoses[diagnosisCount].fee = atof(token);
        
        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        diagnoses[diagnosisCount].isUnlocked = atoi(token);
        
        diagnosisCount++;
    }
    
    fclose(file);
}

void saveDiagnoses() {
    FILE* file = fopen("data/diagnoses.txt", "w");
    if (file == NULL) {
        printf(COLOR_BRIGHT_RED "Error saving diagnoses!\n" COLOR_RESET);
        return;
    }
    
    for (int i = 0; i < diagnosisCount; i++) {
        fprintf(file, "%s|%s|%s|%s|%.2f|%d\n",
                diagnoses[i].diagnosisID,
                diagnoses[i].appointmentID,
                diagnoses[i].doctorID,
                diagnoses[i].report,
                diagnoses[i].fee,
                diagnoses[i].isUnlocked);
    }
    
    fclose(file);
}

void loadSchedule() {
    FILE* file = fopen("data/schedule.txt", "r");
    if (file == NULL) {
        scheduleCount = 0;
        return;
    }
    
    char line[500];
    scheduleCount = 0;
    
    while (fgets(line, sizeof(line), file) && scheduleCount < MAX_SCHEDULE) {
        char* token = strtok(line, "|");
        if (token == NULL) continue;
        strcpy(schedules[scheduleCount].doctorID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(schedules[scheduleCount].date, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(schedules[scheduleCount].timeSlot, token);
        
        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        schedules[scheduleCount].isBooked = atoi(token);
        
        scheduleCount++;
    }
    
    fclose(file);
}

void saveSchedule() {
    FILE* file = fopen("data/schedule.txt", "w");
    if (file == NULL) {
        printf(COLOR_BRIGHT_RED "Error saving schedule!\n" COLOR_RESET);
        return;
    }
    
    for (int i = 0; i < scheduleCount; i++) {
        fprintf(file, "%s|%s|%s|%d\n",
                schedules[i].doctorID,
                schedules[i].date,
                schedules[i].timeSlot,
                schedules[i].isBooked);
    }
    
    fclose(file);
}

void loadTransactions() {
    FILE* file = fopen("data/transactions.txt", "r");
    if (file == NULL) {
        transactionCount = 0;
        return;
    }
    
    char line[500];
    transactionCount = 0;
    
    while (fgets(line, sizeof(line), file) && transactionCount < MAX_TRANSACTIONS) {
        char* token = strtok(line, "|");
        if (token == NULL) continue;
        strcpy(transactions[transactionCount].transactionID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(transactions[transactionCount].ownerID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(transactions[transactionCount].doctorID, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        transactions[transactionCount].amount = atof(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        transactions[transactionCount].commission = atof(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(transactions[transactionCount].date, token);
        
        token = strtok(NULL, "|\n");
        if (token == NULL) continue;
        strcpy(transactions[transactionCount].type, token);
        
        transactionCount++;
    }
    
    fclose(file);
}

void saveTransactions() {
    FILE* file = fopen("data/transactions.txt", "w");
    if (file == NULL) {
        printf(COLOR_BRIGHT_RED "Error saving transactions!\n" COLOR_RESET);
        return;
    }
    
    for (int i = 0; i < transactionCount; i++) {
        fprintf(file, "%s|%s|%s|%.2f|%.2f|%s|%s\n",
                transactions[i].transactionID,
                transactions[i].ownerID,
                transactions[i].doctorID,
                transactions[i].amount,
                transactions[i].commission,
                transactions[i].date,
                transactions[i].type);
    }
    
    fclose(file);
}

void loadSettings() {
    FILE* file = fopen("data/hospital_settings.txt", "r");
    if (file == NULL) {
        // Default settings
        settings.minFee = 50.0;
        settings.maxFee = 500.0;
        settings.commissionRate = 0.10;
        settings.totalEarnings = 0.0;
        strcpy(settings.adminPassword, "admin123");
        return;
    }
    
    char line[200];
    while (fgets(line, sizeof(line), file)) {
        char* name = strtok(line, "|");
        char* value = strtok(NULL, "|\n");
        
        if (name == NULL || value == NULL) continue;
        
        if (strcmp(name, "MIN_FEE") == 0) {
            settings.minFee = atof(value);
        } else if (strcmp(name, "MAX_FEE") == 0) {
            settings.maxFee = atof(value);
        } else if (strcmp(name, "COMMISSION_RATE") == 0) {
            settings.commissionRate = atof(value);
        } else if (strcmp(name, "TOTAL_EARNINGS") == 0) {
            settings.totalEarnings = atof(value);
        } else if (strcmp(name, "ADMIN_PASSWORD") == 0) {
            strcpy(settings.adminPassword, value);
        }
    }
    
    fclose(file);
}

void saveSettings() {
    FILE* file = fopen("data/hospital_settings.txt", "w");
    if (file == NULL) {
        printf(COLOR_BRIGHT_RED "Error saving settings!\n" COLOR_RESET);
        return;
    }
    
    fprintf(file, "MIN_FEE|%.2f\n", settings.minFee);
    fprintf(file, "MAX_FEE|%.2f\n", settings.maxFee);
    fprintf(file, "COMMISSION_RATE|%.2f\n", settings.commissionRate);
    fprintf(file, "TOTAL_EARNINGS|%.2f\n", settings.totalEarnings);
    fprintf(file, "ADMIN_PASSWORD|%s\n", settings.adminPassword);
    
    fclose(file);
}

void loadAllData() {
    loadUsers();
    loadDoctors();
    loadAppointments();
    loadDiagnoses();
    loadSchedule();
    loadTransactions();
    loadSettings();
}

void saveAllData() {
    saveUsers();
    saveDoctors();
    saveAppointments();
    saveDiagnoses();
    saveSchedule();
    saveTransactions();
    saveSettings();
}

// ============================================================================
// HELPER FUNCTIONS
// ============================================================================

User* findUserByID(char* userID) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].userID, userID) == 0) {
            return &users[i];
        }
    }
    return NULL;
}

Doctor* findDoctorByID(char* doctorID) {
    for (int i = 0; i < doctorCount; i++) {
        if (strcmp(doctors[i].doctorID, doctorID) == 0) {
            return &doctors[i];
        }
    }
    return NULL;
}

Appointment* findAppointmentByID(char* appointmentID) {
    for (int i = 0; i < appointmentCount; i++) {
        if (strcmp(appointments[i].appointmentID, appointmentID) == 0) {
            return &appointments[i];
        }
    }
    return NULL;
}

Diagnosis* findDiagnosisByAppointmentID(char* appointmentID) {
    for (int i = 0; i < diagnosisCount; i++) {
        if (strcmp(diagnoses[i].appointmentID, appointmentID) == 0) {
            return &diagnoses[i];
        }
    }
    return NULL;
}

int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int getDaysInMonth(int month, int year) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}

int compareDates(char* date1, char* date2) {
    return strcmp(date1, date2);
}

int isValidDate(char* date) {
    int year, month, day;
    if (sscanf(date, "%d-%d-%d", &year, &month, &day) != 3) return 0;
    if (year < 2025 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > getDaysInMonth(month, year)) return 0;
    return 1;
}

// ============================================================================
// AUTHENTICATION FUNCTIONS
// ============================================================================

// Smart login function that handles all user types
void smartLogin() {
    clearScreen();
    printHeader("Main Menu > Login");
    
    char identifier[50];
    printf("Enter Username or ID: ");
    fgets(identifier, sizeof(identifier), stdin);
    trimNewline(identifier);
    
    // Check if admin
    if (strcmp(identifier, "admin") == 0) {
        printf("Enter Password: ");
        char password[50];
        fgets(password, sizeof(password), stdin);
        trimNewline(password);
        
        if (strcmp(password, settings.adminPassword) == 0) {
            printf(COLOR_BRIGHT_GREEN "\nAdmin login successful!\n" COLOR_RESET);
            pauseScreen();
            adminDashboard();
        } else {
            printf(COLOR_BRIGHT_RED "\nInvalid password!\n" COLOR_RESET);
            pauseScreen();
        }
        return;
    }
    
    // Search for user by username or ID
    User* foundUser = NULL;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, identifier) == 0 || 
            strcmp(users[i].userID, identifier) == 0) {
            foundUser = &users[i];
            break;
        }
    }
    
    if (foundUser == NULL) {
        printf(COLOR_BRIGHT_RED "\nUser not found! Please check your username/ID.\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    // User found, now ask for password
    printf(COLOR_BRIGHT_GREEN "\nUser found: %s (%s)\n" COLOR_RESET, foundUser->username, foundUser->userID);
    printf("\nEnter Password: ");
    char password[50];
    fgets(password, sizeof(password), stdin);
    trimNewline(password);
    
    // Validate password
    if (strcmp(foundUser->password, password) != 0) {
        printf(COLOR_BRIGHT_RED "\nInvalid password!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    // Password correct, route to appropriate dashboard
    printf(COLOR_BRIGHT_GREEN "\nLogin successful! Welcome, %s (%s)\n" COLOR_RESET, 
           foundUser->username, foundUser->userType);
    pauseScreen();
    
    if (strcmp(foundUser->userType, "DOCTOR") == 0) {
        doctorDashboard(foundUser);
    } else if (strcmp(foundUser->userType, "OWNER") == 0) {
        petOwnerDashboard(foundUser);
    } else {
        printf(COLOR_BRIGHT_RED "\nUnknown user type!\n" COLOR_RESET);
        pauseScreen();
    }
}

// Not using it for the time being
int adminLogin() {
    char password[50];
    clearScreen();
    printHeader("Main Menu > Admin Login");
    
    printf("Enter Admin Password: ");
    scanf("%s", password);
    clearInputBuffer();
    
    if (strcmp(password, settings.adminPassword) == 0) {
        printf(COLOR_BRIGHT_GREEN "\nLogin successful!\n" COLOR_RESET);
        pauseScreen();
        return 1;
    } else {
        printf(COLOR_BRIGHT_RED "\nInvalid password!\n" COLOR_RESET);
        pauseScreen();
        return 0;
    }
}

// Not using it for the time being
User* userLogin(char* username, char* password) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 && 
            strcmp(users[i].password, password) == 0) {
            return &users[i];
        }
    }
    return NULL;
}

void registerUser(char* userType) {
    clearScreen();
    char breadcrumb[200];
    sprintf(breadcrumb, "Main Menu > %s Registration", 
            strcmp(userType, "DOCTOR") == 0 ? "Doctor" : "Pet Owner");
    printHeader(breadcrumb);
    
    if (userCount >= MAX_USERS) {
        printf(COLOR_BRIGHT_RED "Error: Maximum users reached!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    User newUser;
    
    printf("Enter Username: ");
    fgets(newUser.username, sizeof(newUser.username), stdin);
    trimNewline(newUser.username);
    
    // Check if username exists
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, newUser.username) == 0) {
            printf(COLOR_BRIGHT_RED "\nUsername already exists! Please try another.\n" COLOR_RESET);
            pauseScreen();
            return;
        }
    }
    
    printf("Enter Password: ");
    fgets(newUser.password, sizeof(newUser.password), stdin);
    trimNewline(newUser.password);
    
    strcpy(newUser.userType, userType);
    newUser.walletBalance = 0.0;
    
    if (strcmp(userType, "DOCTOR") == 0) {
        generateUserID("D", newUser.userID);
        
        // Also add to doctors table
        Doctor newDoctor;
        strcpy(newDoctor.doctorID, newUser.userID);
        
        printf("Enter Doctor Name: ");
        fgets(newDoctor.name, sizeof(newDoctor.name), stdin);
        trimNewline(newDoctor.name);
        
        printf("Enter Specialization: ");
        fgets(newDoctor.specialization, sizeof(newDoctor.specialization), stdin);
        trimNewline(newDoctor.specialization);
        
        newDoctor.isActive = 1;
        
        doctors[doctorCount++] = newDoctor;
        saveDoctors();
    } else {
        generateUserID("U", newUser.userID);
    }
    
    users[userCount++] = newUser;
    saveUsers();
    
    printf(COLOR_BRIGHT_GREEN "\nRegistration successful!" COLOR_RESET " Your ID is: " COLOR_BRIGHT_YELLOW "%s\n" COLOR_RESET, newUser.userID);
    pauseScreen();
}

// ============================================================================
// PAYMENT FUNCTIONS
// ============================================================================

int validateFee(float fee) {
    return fee >= settings.minFee && fee <= settings.maxFee;
}

float calculateCommission(float amount) {
    return amount * settings.commissionRate;
}

void processPayment(char* ownerID, char* doctorID, float amount) {
    User* owner = findUserByID(ownerID);
    User* doctor = findUserByID(doctorID);
    
    if (owner == NULL || doctor == NULL) {
        printf(COLOR_BRIGHT_RED "Error: User not found!\n" COLOR_RESET);
        return;
    }
    
    if (owner->walletBalance < amount) {
        printf(COLOR_BRIGHT_RED "Insufficient wallet balance!" COLOR_RESET " Current balance: " COLOR_YELLOW "$%.2f\n" COLOR_RESET, owner->walletBalance);
        return;
    }
    
    float commission = calculateCommission(amount);
    float doctorAmount = amount - commission;
    
    owner->walletBalance -= amount;
    doctor->walletBalance += doctorAmount;
    settings.totalEarnings += commission;
    
    // Create transaction record
    Transaction newTrans;
    generateTransactionID(newTrans.transactionID);
    strcpy(newTrans.ownerID, ownerID);
    strcpy(newTrans.doctorID, doctorID);
    newTrans.amount = amount;
    newTrans.commission = commission;
    getCurrentDate(newTrans.date);
    strcpy(newTrans.type, "DIAGNOSIS_FEE");
    
    transactions[transactionCount++] = newTrans;
    
    saveUsers();
    saveTransactions();
    saveSettings();
    
    printf(COLOR_BRIGHT_GREEN "\nPayment successful!\n" COLOR_RESET);
    printf(COLOR_BLUE "Amount paid: " COLOR_RESET COLOR_YELLOW "$%.2f\n" COLOR_RESET, amount);
    printf(COLOR_BLUE "Hospital commission: " COLOR_RESET COLOR_YELLOW "$%.2f\n" COLOR_RESET, commission);
    printf(COLOR_BLUE "Doctor received: " COLOR_RESET COLOR_YELLOW "$%.2f\n" COLOR_RESET, doctorAmount);
    printf(COLOR_BLUE "Your remaining balance: " COLOR_RESET COLOR_YELLOW "$%.2f\n" COLOR_RESET, owner->walletBalance);
}

// ============================================================================
// CALENDAR/SCHEDULING FUNCTIONS
// ============================================================================

int isSlotAvailable(char* doctorID, char* date, char* timeSlot) {
    for (int i = 0; i < scheduleCount; i++) {
        if (strcmp(schedules[i].doctorID, doctorID) == 0 &&
            strcmp(schedules[i].date, date) == 0 &&
            strcmp(schedules[i].timeSlot, timeSlot) == 0) {
            return !schedules[i].isBooked;
        }
    }
    return 0; // Slot doesn't exist
}

void bookSlot(char* doctorID, char* date, char* timeSlot) {
    for (int i = 0; i < scheduleCount; i++) {
        if (strcmp(schedules[i].doctorID, doctorID) == 0 &&
            strcmp(schedules[i].date, date) == 0 &&
            strcmp(schedules[i].timeSlot, timeSlot) == 0) {
            schedules[i].isBooked = 1;
            saveSchedule();
            return;
        }
    }
}

void viewAvailableSlots(char* doctorID, char* date) {
    printf("\nAvailable slots for %s:\n", date);
    printf("-----------------------------\n");
    
    int found = 0;
    for (int i = 0; i < scheduleCount; i++) {
        if (strcmp(schedules[i].doctorID, doctorID) == 0 &&
            strcmp(schedules[i].date, date) == 0 &&
            !schedules[i].isBooked) {
            printf("%d. %s\n", found + 1, schedules[i].timeSlot);
            found++;
        }
    }
    
    if (found == 0) {
        printf("No available slots for this date.\n");
    }
}

// ============================================================================
// ADMIN FUNCTIONS
// ============================================================================

void viewDoctors() {
    clearScreen();
    printHeader("Main Menu > Admin Dashboard > View Doctors");
    
    printf("%-10s %-30s %-20s %-10s\n", "Doctor ID", "Name", "Specialization", "Status");
    printf("--------------------------------------------------------------------------\n");
    
    for (int i = 0; i < doctorCount; i++) {
        printf("%-10s %-30s %-20s %-10s\n",
               doctors[i].doctorID,
               doctors[i].name,
               doctors[i].specialization,
               doctors[i].isActive ? "Active" : "Inactive");
    }
    
    if (doctorCount == 0) {
        printf("No doctors registered yet.\n");
    }
}

void addDoctor() {
    clearScreen();
    printHeader("Main Menu > Admin Dashboard > Add Doctor");
    
    registerUser("DOCTOR");
}

void deactivateDoctor() {
    clearScreen();
    printHeader("Main Menu > Admin Dashboard > Deactivate Doctor");
    
    viewDoctors();
    
    char doctorID[20];
    printf("\nEnter Doctor ID to deactivate (or 0 to cancel): ");
    scanf("%s", doctorID);
    clearInputBuffer();
    
    if (strcmp(doctorID, "0") == 0) return;
    
    Doctor* doc = findDoctorByID(doctorID);
    if (doc == NULL) {
        printf("Doctor not found!\n");
        pauseScreen();
        return;
    }
    
    if (doc->isActive == 0) {
        printf(COLOR_YELLOW "Doctor is already inactive!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    doc->isActive = 0;
    saveDoctors();
    
    printf(COLOR_BRIGHT_GREEN "\nDoctor %s has been deactivated.\n" COLOR_RESET, doctorID);
    pauseScreen();
}

void viewHospitalEarnings() {
    clearScreen();
    printHeader("Main Menu > Admin Dashboard > Hospital Earnings");
    
    printf(COLOR_BLUE "Total Hospital Earnings (Commission): " COLOR_RESET COLOR_BRIGHT_GREEN "$%.2f\n" COLOR_RESET, settings.totalEarnings);
    printf(COLOR_BLUE "\nCommission Rate: " COLOR_RESET COLOR_YELLOW "%.0f%%\n" COLOR_RESET, settings.commissionRate * 100);
    printf(COLOR_BLUE "Fee Range: " COLOR_RESET COLOR_YELLOW "$%.2f - $%.2f\n" COLOR_RESET, settings.minFee, settings.maxFee);
}

void viewTransactionHistory() {
    clearScreen();
    printHeader("Main Menu > Admin Dashboard > Transaction History");
    
    printf("%-10s %-10s %-10s %-10s %-12s %-12s %-15s\n",
           "Trans ID", "Owner ID", "Doctor ID", "Amount", "Commission", "Date", "Type");
    printf("-------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < transactionCount; i++) {
        printf("%-10s %-10s %-10s $%-9.2f $%-11.2f %-12s %-15s\n",
               transactions[i].transactionID,
               transactions[i].ownerID,
               transactions[i].doctorID,
               transactions[i].amount,
               transactions[i].commission,
               transactions[i].date,
               transactions[i].type);
    }
    
    if (transactionCount == 0) {
        printf("No transactions yet.\n");
    }
}

// ============================================================================
// ADMIN CRUD FUNCTIONS - USERS
// ============================================================================

void viewAllUsers() {
    clearScreen();
    printHeader("Admin > Manage Users > View All Users");
    
    printf("%-10s %-20s %-20s %-10s %-15s\n", "User ID", "Username", "Password", "Type", "Wallet");
    printf("-------------------------------------------------------------------------\n");
    
    for (int i = 0; i < userCount; i++) {
        printf("%-10s %-20s %-20s %-10s $%-14.2f\n",
               users[i].userID,
               users[i].username,
               users[i].password,
               users[i].userType,
               users[i].walletBalance);
    }
    
    if (userCount == 0) {
        printf(COLOR_YELLOW "No users found.\n" COLOR_RESET);
    }
}

void editUser() {
    clearScreen();
    printHeader("Admin > Manage Users > Edit User");
    
    viewAllUsers();
    
    char userID[20];
    printf("\nEnter User ID to edit (or 0 to cancel): ");
    scanf("%s", userID);
    clearInputBuffer();
    
    if (strcmp(userID, "0") == 0) return;
    
    User* user = findUserByID(userID);
    if (user == NULL) {
        printf(COLOR_BRIGHT_RED "\nUser not found!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf(COLOR_BLUE "\nEditing user: " COLOR_RESET "%s\n\n", user->username);
    printf("1. Edit Username\n");
    printf("2. Edit Password\n");
    printf("3. Edit Wallet Balance\n");
    printf("0. Cancel\n\n");
    printf("Enter your choice: ");
    
    int choice;
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    switch (choice) {
        case 1:
            printf("Enter new username: ");
            fgets(user->username, sizeof(user->username), stdin);
            trimNewline(user->username);
            break;
        case 2:
            printf("Enter new password: ");
            fgets(user->password, sizeof(user->password), stdin);
            trimNewline(user->password);
            break;
        case 3:
            printf("Enter new wallet balance: $");
            if (scanf("%f", &user->walletBalance) != 1) {
                clearInputBuffer();
                printf(COLOR_BRIGHT_RED "Invalid amount!\n" COLOR_RESET);
                pauseScreen();
                return;
            }
            clearInputBuffer();
            break;
        case 0:
            return;
        default:
            printf(COLOR_BRIGHT_RED "Invalid choice!\n" COLOR_RESET);
            pauseScreen();
            return;
    }
    
    saveUsers();
    printf(COLOR_BRIGHT_GREEN "\nUser updated successfully!\n" COLOR_RESET);
    pauseScreen();
}

void deleteUser() {
    clearScreen();
    printHeader("Admin > Manage Users > Delete User");
    
    viewAllUsers();
    
    char userID[20];
    printf("\nEnter User ID to delete (or 0 to cancel): ");
    scanf("%s", userID);
    clearInputBuffer();
    
    if (strcmp(userID, "0") == 0) return;
    
    if (strcmp(userID, "ADMIN") == 0) {
        printf(COLOR_BRIGHT_RED "\nCannot delete admin account!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    int index = -1;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].userID, userID) == 0) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        printf(COLOR_BRIGHT_RED "\nUser not found!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf(COLOR_YELLOW "\nAre you sure you want to delete user '%s'? (y/n): " COLOR_RESET, users[index].username);
    char confirm;
    scanf(" %c", &confirm);
    clearInputBuffer();
    
    if (confirm != 'y' && confirm != 'Y') {
        printf("Deletion cancelled.\n");
        pauseScreen();
        return;
    }
    
    // Shift array elements
    for (int i = index; i < userCount - 1; i++) {
        users[i] = users[i + 1];
    }
    userCount--;
    
    saveUsers();
    printf(COLOR_BRIGHT_GREEN "\nUser deleted successfully!\n" COLOR_RESET);
    pauseScreen();
}

void manageUsers() {
    int choice;
    
    while (1) {
        clearScreen();
        printHeader("Admin > Manage Users");
        
        printf("1. View All Users\n");
        printf("2. Edit User\n");
        printf("3. Delete User\n");
        printf("0. Back\n\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                viewAllUsers();
                pauseScreen();
                break;
            case 2:
                editUser();
                break;
            case 3:
                deleteUser();
                break;
            case 0:
                return;
            default:
                printf(COLOR_BRIGHT_RED "Invalid choice!\n" COLOR_RESET);
                pauseScreen();
        }
    }
}

// ============================================================================
// ADMIN CRUD FUNCTIONS - DOCTORS
// ============================================================================

void editDoctor() {
    clearScreen();
    printHeader("Admin > Manage Doctors > Edit Doctor");
    
    viewDoctors();
    
    char doctorID[20];
    printf("\nEnter Doctor ID to edit (or 0 to cancel): ");
    scanf("%s", doctorID);
    clearInputBuffer();
    
    if (strcmp(doctorID, "0") == 0) return;
    
    Doctor* doc = findDoctorByID(doctorID);
    if (doc == NULL) {
        printf(COLOR_BRIGHT_RED "\nDoctor not found!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf(COLOR_BLUE "\nEditing doctor: " COLOR_RESET "%s\n\n", doc->name);
    printf("1. Edit Name\n");
    printf("2. Edit Specialization\n");
    printf("3. Toggle Active Status\n");
    printf("0. Cancel\n\n");
    printf("Enter your choice: ");
    
    int choice;
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    switch (choice) {
        case 1:
            printf("Enter new name: ");
            fgets(doc->name, sizeof(doc->name), stdin);
            trimNewline(doc->name);
            break;
        case 2:
            printf("Enter new specialization: ");
            fgets(doc->specialization, sizeof(doc->specialization), stdin);
            trimNewline(doc->specialization);
            break;
        case 3:
            doc->isActive = !doc->isActive;
            printf(COLOR_BRIGHT_GREEN "Status changed to: %s\n" COLOR_RESET, doc->isActive ? "Active" : "Inactive");
            break;
        case 0:
            return;
        default:
            printf(COLOR_BRIGHT_RED "Invalid choice!\n" COLOR_RESET);
            pauseScreen();
            return;
    }
    
    saveDoctors();
    printf(COLOR_BRIGHT_GREEN "\nDoctor updated successfully!\n" COLOR_RESET);
    pauseScreen();
}

void deleteDoctor() {
    clearScreen();
    printHeader("Admin > Manage Doctors > Delete Doctor");
    
    viewDoctors();
    
    char doctorID[20];
    printf("\nEnter Doctor ID to delete (or 0 to cancel): ");
    scanf("%s", doctorID);
    clearInputBuffer();
    
    if (strcmp(doctorID, "0") == 0) return;
    
    int docIndex = -1;
    for (int i = 0; i < doctorCount; i++) {
        if (strcmp(doctors[i].doctorID, doctorID) == 0) {
            docIndex = i;
            break;
        }
    }
    
    if (docIndex == -1) {
        printf(COLOR_BRIGHT_RED "\nDoctor not found!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf(COLOR_YELLOW "\nAre you sure? (y/n): " COLOR_RESET);
    char confirm;
    scanf(" %c", &confirm);
    clearInputBuffer();
    
    if (confirm != 'y' && confirm != 'Y') return;
    
    // Shift array
    for (int i = docIndex; i < doctorCount - 1; i++) {
        doctors[i] = doctors[i + 1];
    }
    doctorCount--;
    
    // Also remove from users
    int userIndex = -1;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].userID, doctorID) == 0) {
            userIndex = i;
            break;
        }
    }
    
    if (userIndex != -1) {
        for (int i = userIndex; i < userCount - 1; i++) {
            users[i] = users[i + 1];
        }
        userCount--;
        saveUsers();
    }
    
    saveDoctors();
    printf(COLOR_BRIGHT_GREEN "\nDoctor deleted successfully!\n" COLOR_RESET);
    pauseScreen();
}

// ============================================================================
// ADMIN CRUD FUNCTIONS - APPOINTMENTS
// ============================================================================

void viewAllAppointments() {
    clearScreen();
    printHeader("Admin > Manage Appointments > View All");
    
    printf("%-10s %-10s %-10s %-15s %-12s %-8s %-15s\n",
           "Appt ID", "Owner ID", "Doctor ID", "Pet Name", "Date", "Time", "Status");
    printf("--------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < appointmentCount; i++) {
        printf("%-10s %-10s %-10s %-15s %-12s %-8s %-15s\n",
               appointments[i].appointmentID,
               appointments[i].ownerID,
               appointments[i].doctorID,
               appointments[i].petName,
               appointments[i].date,
               appointments[i].timeSlot,
               appointments[i].status);
    }
    
    if (appointmentCount == 0) {
        printf(COLOR_YELLOW "No appointments found.\n" COLOR_RESET);
    }
}

void editAppointment() {
    clearScreen();
    printHeader("Admin > Manage Appointments > Edit");
    
    viewAllAppointments();
    
    char apptID[20];
    printf("\nEnter Appointment ID (or 0 to cancel): ");
    scanf("%s", apptID);
    clearInputBuffer();
    
    if (strcmp(apptID, "0") == 0) return;
    
    Appointment* appt = findAppointmentByID(apptID);
    if (appt == NULL) {
        printf(COLOR_BRIGHT_RED "\nAppointment not found!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf("\n1. Edit Date\n2. Edit Time Slot\n3. Edit Status\n0. Cancel\n\nChoice: ");
    int choice;
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    switch (choice) {
        case 1:
            printf("Enter new date (YYYY-MM-DD): ");
            scanf("%s", appt->date);
            clearInputBuffer();
            break;
        case 2:
            printf("Enter new time (HH:MM): ");
            scanf("%s", appt->timeSlot);
            clearInputBuffer();
            break;
        case 3:
            printf("Enter new status (PENDING/DIAGNOSED/PAID): ");
            scanf("%s", appt->status);
            clearInputBuffer();
            break;
        case 0:
            return;
    }
    
    saveAppointments();
    printf(COLOR_BRIGHT_GREEN "\nAppointment updated!\n" COLOR_RESET);
    pauseScreen();
}

void deleteAppointment() {
    clearScreen();
    printHeader("Admin > Manage Appointments > Delete");
    
    viewAllAppointments();
    
    char apptID[20];
    printf("\nEnter Appointment ID (or 0 to cancel): ");
    scanf("%s", apptID);
    clearInputBuffer();
    
    if (strcmp(apptID, "0") == 0) return;
    
    int index = -1;
    for (int i = 0; i < appointmentCount; i++) {
        if (strcmp(appointments[i].appointmentID, apptID) == 0) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        printf(COLOR_BRIGHT_RED "\nNot found!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf(COLOR_YELLOW "\nDelete this appointment? (y/n): " COLOR_RESET);
    char confirm;
    scanf(" %c", &confirm);
    clearInputBuffer();
    
    if (confirm != 'y' && confirm != 'Y') return;
    
    for (int i = index; i < appointmentCount - 1; i++) {
        appointments[i] = appointments[i + 1];
    }
    appointmentCount--;
    
    saveAppointments();
    printf(COLOR_BRIGHT_GREEN "\nAppointment deleted!\n" COLOR_RESET);
    pauseScreen();
}

void manageAppointments() {
    int choice;
    
    while (1) {
        clearScreen();
        printHeader("Admin > Manage Appointments");
        
        printf("1. View All Appointments\n");
        printf("2. Edit Appointment\n");
        printf("3. Delete Appointment\n");
        printf("0. Back\n\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                viewAllAppointments();
                pauseScreen();
                break;
            case 2:
                editAppointment();
                break;
            case 3:
                deleteAppointment();
                break;
            case 0:
                return;
            default:
                printf(COLOR_BRIGHT_RED "Invalid!\n" COLOR_RESET);
                pauseScreen();
        }
    }
}

// ============================================================================
// ADMIN CRUD FUNCTIONS - DIAGNOSES, SCHEDULES, TRANSACTIONS (Simplified)
// ============================================================================

void viewAllDiagnoses() {
    clearScreen();
    printHeader("Admin > View All Diagnoses");
    
    printf("%-10s %-10s %-10s %-10s %-10s\n", "Diag ID", "Appt ID", "Doctor ID", "Fee", "Unlocked");
    printf("-------------------------------------------------------\n");
    
    for (int i = 0; i < diagnosisCount; i++) {
        printf("%-10s %-10s %-10s $%-9.2f %-10s\n",
               diagnoses[i].diagnosisID,
               diagnoses[i].appointmentID,
               diagnoses[i].doctorID,
               diagnoses[i].fee,
               diagnoses[i].isUnlocked ? "Yes" : "No");
    }
}

void viewAllSchedules() {
    clearScreen();
    printHeader("Admin > View All Schedules");
    
    printf("%-10s %-12s %-8s %-10s\n", "Doctor ID", "Date", "Time", "Status");
    printf("-----------------------------------------------\n");
    
    for (int i = 0; i < scheduleCount; i++) {
        printf("%-10s %-12s %-8s %-10s\n",
               schedules[i].doctorID,
               schedules[i].date,
               schedules[i].timeSlot,
               schedules[i].isBooked ? "Booked" : "Available");
    }
}

void systemSettings() {
    clearScreen();
    printHeader("Admin > System Settings");
    
    printf(COLOR_BLUE "Current Settings:\n\n" COLOR_RESET);
    printf("1. Min Fee: " COLOR_YELLOW "$%.2f\n" COLOR_RESET, settings.minFee);
    printf("2. Max Fee: " COLOR_YELLOW "$%.2f\n" COLOR_RESET, settings.maxFee);
    printf("3. Commission Rate: " COLOR_YELLOW "%.0f%%\n" COLOR_RESET, settings.commissionRate * 100);
    printf("4. Admin Password: " COLOR_YELLOW "%s\n" COLOR_RESET, settings.adminPassword);
    printf("0. Back\n\n");
    printf("Enter option to edit: ");
    
    int choice;
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    switch (choice) {
        case 1:
            printf("Enter new min fee: $");
            scanf("%f", &settings.minFee);
            clearInputBuffer();
            break;
        case 2:
            printf("Enter new max fee: $");
            scanf("%f", &settings.maxFee);
            clearInputBuffer();
            break;
        case 3:
            printf("Enter new commission rate (0.01-0.99): ");
            scanf("%f", &settings.commissionRate);
            clearInputBuffer();
            break;
        case 4:
            printf("Enter new admin password: ");
            fgets(settings.adminPassword, sizeof(settings.adminPassword), stdin);
            trimNewline(settings.adminPassword);
            break;
        case 0:
            return;
    }
    
    saveSettings();
    printf(COLOR_BRIGHT_GREEN "\nSettings updated!\n" COLOR_RESET);
    pauseScreen();
}

void adminDashboard() {
    int choice;
    
    while (1) {
        clearScreen();
        printHeader("Admin Dashboard");
        
        printf(COLOR_BRIGHT_CYAN "System Management\n\n" COLOR_RESET);
        printf(" 1. Manage Users\n");
        printf(" 2. Manage Doctors\n");
        printf(" 3. Manage Appointments\n");
        printf(" 4. View All Diagnoses\n");
        printf(" 5. View All Schedules\n");
        printf(" 6. View All Transactions\n");
        printf(" 7. View Hospital Earnings\n");
        printf(" 8. System Settings\n");
        printf(" 0. Logout\n\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                manageUsers();
                break;
            case 2: {
                clearScreen();
                printHeader("Admin > Manage Doctors");
                printf("1. View All\n2. Add New\n3. Edit\n4. Deactivate\n5. Delete\n0. Back\n\nChoice: ");
                int docChoice;
                if (scanf("%d", &docChoice) != 1) {
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();
                switch (docChoice) {
                    case 1: viewDoctors(); pauseScreen(); break;
                    case 2: addDoctor(); break;
                    case 3: editDoctor(); break;
                    case 4: deactivateDoctor(); break;
                    case 5: deleteDoctor(); break;
                }
                break;
            }
            case 3:
                manageAppointments();
                break;
            case 4:
                viewAllDiagnoses();
                pauseScreen();
                break;
            case 5:
                viewAllSchedules();
                pauseScreen();
                break;
            case 6:
                viewTransactionHistory();
                pauseScreen();
                break;
            case 7:
                viewHospitalEarnings();
                pauseScreen();
                break;
            case 8:
                systemSettings();
                break;
            case 0:
                return;
            default:
                printf(COLOR_BRIGHT_RED "Invalid choice!\n" COLOR_RESET);
                pauseScreen();
        }
    }
}

// ============================================================================
// DOCTOR FUNCTIONS
// ============================================================================

void viewAppointmentQueue(char* doctorID) {
    clearScreen();
    printHeader("Main Menu > Doctor Dashboard > Appointment Queue");
    
    printf("%-10s %-10s %-15s %-12s %-8s %-15s\n",
           "Appt ID", "Owner ID", "Pet Name", "Date", "Time", "Status");
    printf("----------------------------------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < appointmentCount; i++) {
        if (strcmp(appointments[i].doctorID, doctorID) == 0) {
            printf("%-10s %-10s %-15s %-12s %-8s %-15s\n",
                   appointments[i].appointmentID,
                   appointments[i].ownerID,
                   appointments[i].petName,
                   appointments[i].date,
                   appointments[i].timeSlot,
                   appointments[i].status);
            found++;
        }
    }
    
    if (found == 0) {
        printf("No appointments in queue.\n");
    }
}

void readSymptoms(char* doctorID) {
    clearScreen();
    printHeader("Main Menu > Doctor Dashboard > Read Symptoms");
    
    viewAppointmentQueue(doctorID);
    
    char apptID[20];
    printf("\nEnter Appointment ID to view symptoms (or 0 to cancel): ");
    scanf("%s", apptID);
    clearInputBuffer();
    
    if (strcmp(apptID, "0") == 0) return;
    
    Appointment* appt = findAppointmentByID(apptID);
    if (appt == NULL || strcmp(appt->doctorID, doctorID) != 0) {
        printf(COLOR_BRIGHT_RED "Appointment not found or not assigned to you!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf("\n=== Appointment Details ===\n");
    printf("Pet Name: %s\n", appt->petName);
    printf("Owner ID: %s\n", appt->ownerID);
    printf("Date: %s\n", appt->date);
    printf("Time: %s\n", appt->timeSlot);
    printf("\nSymptoms:\n%s\n", appt->symptoms);
    
    pauseScreen();
}

void writeDiagnosisReport(char* doctorID) {
    clearScreen();
    printHeader("Main Menu > Doctor Dashboard > Write Diagnosis");
    
    // Show pending appointments
    printf("Pending Appointments:\n");
    printf("%-10s %-15s %-12s %-8s\n", "Appt ID", "Pet Name", "Date", "Time");
    printf("--------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < appointmentCount; i++) {
        if (strcmp(appointments[i].doctorID, doctorID) == 0 &&
            strcmp(appointments[i].status, "PENDING") == 0) {
            printf("%-10s %-15s %-12s %-8s\n",
                   appointments[i].appointmentID,
                   appointments[i].petName,
                   appointments[i].date,
                   appointments[i].timeSlot);
            found++;
        }
    }
    
    if (found == 0) {
        printf("No pending appointments.\n");
        pauseScreen();
        return;
    }
    
    char apptID[20];
    printf("\nEnter Appointment ID to diagnose (or 0 to cancel): ");
    scanf("%s", apptID);
    clearInputBuffer();
    
    if (strcmp(apptID, "0") == 0) return;
    
    Appointment* appt = findAppointmentByID(apptID);
    if (appt == NULL || strcmp(appt->doctorID, doctorID) != 0 ||
        strcmp(appt->status, "PENDING") != 0) {
        printf(COLOR_BRIGHT_RED "Invalid appointment!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf("\nSymptoms: %s\n\n", appt->symptoms);
    
    Diagnosis newDiag;
    generateDiagnosisID(newDiag.diagnosisID);
    strcpy(newDiag.appointmentID, apptID);
    strcpy(newDiag.doctorID, doctorID);
    newDiag.isUnlocked = 0;
    
    printf("Enter Diagnosis Report:\n");
    fgets(newDiag.report, sizeof(newDiag.report), stdin);
    trimNewline(newDiag.report);
    
    printf("\nEnter Fee ($%.2f - $%.2f): $", settings.minFee, settings.maxFee);
    if (scanf("%f", &newDiag.fee) != 1) {
        clearInputBuffer();
        printf(COLOR_BRIGHT_RED "Invalid fee!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    clearInputBuffer();
    
    if (!validateFee(newDiag.fee)) {
        printf(COLOR_BRIGHT_RED "Fee must be between " COLOR_YELLOW "$%.2f" COLOR_BRIGHT_RED " and " COLOR_YELLOW "$%.2f" COLOR_BRIGHT_RED "!\n" COLOR_RESET, settings.minFee, settings.maxFee);
        pauseScreen();
        return;
    }
    
    diagnoses[diagnosisCount++] = newDiag;
    strcpy(appt->status, "DIAGNOSED");
    
    saveDiagnoses();
    saveAppointments();
    
    printf(COLOR_BRIGHT_GREEN "\nDiagnosis saved successfully!\n" COLOR_RESET);
    pauseScreen();
}

void viewDoctorEarnings(char* doctorID) {
    clearScreen();
    printHeader("Main Menu > Doctor Dashboard > My Earnings");
    
    User* doctor = findUserByID(doctorID);
    if (doctor == NULL) {
        printf("Error: Doctor not found!\n");
        pauseScreen();
        return;
    }
    
    printf("Current Wallet Balance: $%.2f\n\n", doctor->walletBalance);
    
    printf("Transaction History:\n");
    printf("%-10s %-10s %-10s %-12s %-12s\n",
           "Trans ID", "Owner ID", "Amount", "Commission", "Date");
    printf("----------------------------------------------------------------\n");
    
    float totalEarned = 0;
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].doctorID, doctorID) == 0 &&
            strcmp(transactions[i].type, "DIAGNOSIS_FEE") == 0) {
            float received = transactions[i].amount - transactions[i].commission;
            printf("%-10s %-10s $%-9.2f $%-11.2f %-12s\n",
                   transactions[i].transactionID,
                   transactions[i].ownerID,
                   received,
                   transactions[i].commission,
                   transactions[i].date);
            totalEarned += received;
        }
    }
    
    printf("\nTotal Earned: $%.2f\n", totalEarned);
}

void addScheduleSlots(char* doctorID) {
    clearScreen();
    printHeader("Main Menu > Doctor Dashboard > Manage Schedule > Add Slots");
    
    char date[11];
    int startHour, endHour;
    
    printf("Enter Date (YYYY-MM-DD): ");
    scanf("%s", date);
    clearInputBuffer();
    
    if (!isValidDate(date)) {
        printf(COLOR_BRIGHT_RED "Invalid date format!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    // Check if date is in the future
    char currentDate[11];
    getCurrentDate(currentDate);
    if (compareDates(date, currentDate) < 0) {
        printf(COLOR_YELLOW "Cannot add slots for past dates!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf("Enter Start Hour (0-23): ");
    if (scanf("%d", &startHour) != 1 || startHour < 0 || startHour > 23) {
        clearInputBuffer();
        printf(COLOR_BRIGHT_RED "Invalid hour!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf("Enter End Hour (0-23): ");
    if (scanf("%d", &endHour) != 1 || endHour < 0 || endHour > 23 || endHour <= startHour) {
        clearInputBuffer();
        printf(COLOR_BRIGHT_RED "Invalid hour!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    clearInputBuffer();
    
    // Create hourly slots
    int slotsAdded = 0;
    for (int hour = startHour; hour < endHour; hour++) {
        if (scheduleCount >= MAX_SCHEDULE) break;
        
        Schedule newSlot;
        strcpy(newSlot.doctorID, doctorID);
        strcpy(newSlot.date, date);
        sprintf(newSlot.timeSlot, "%02d:00", hour);
        newSlot.isBooked = 0;
        
        // Check if slot already exists
        int exists = 0;
        for (int i = 0; i < scheduleCount; i++) {
            if (strcmp(schedules[i].doctorID, doctorID) == 0 &&
                strcmp(schedules[i].date, date) == 0 &&
                strcmp(schedules[i].timeSlot, newSlot.timeSlot) == 0) {
                exists = 1;
                break;
            }
        }
        
        if (!exists) {
            schedules[scheduleCount++] = newSlot;
            slotsAdded++;
        }
    }
    
    saveSchedule();
    printf(COLOR_BRIGHT_GREEN "\n%d time slot(s) added successfully!\n" COLOR_RESET, slotsAdded);
    pauseScreen();
}

void viewMySchedule(char* doctorID) {
    clearScreen();
    printHeader("Main Menu > Doctor Dashboard > Manage Schedule > View My Schedule");
    
    printf("%-12s %-8s %-10s\n", "Date", "Time", "Status");
    printf("------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < scheduleCount; i++) {
        if (strcmp(schedules[i].doctorID, doctorID) == 0) {
            printf("%-12s %-8s %-10s\n",
                   schedules[i].date,
                   schedules[i].timeSlot,
                   schedules[i].isBooked ? "Booked" : "Available");
            found++;
        }
    }
    
    if (found == 0) {
        printf("No schedule set yet.\n");
    }
}

void manageDoctorSchedule(char* doctorID) {
    int choice;
    
    while (1) {
        clearScreen();
        printHeader("Main Menu > Doctor Dashboard > Manage Schedule");
        
        printf("1. Add Time Slots\n");
        printf("2. View My Schedule\n");
        printf("0. Back\n\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                addScheduleSlots(doctorID);
                break;
            case 2:
                viewMySchedule(doctorID);
                pauseScreen();
                break;
            case 0:
                return;
            default:
                printf(COLOR_BRIGHT_RED "Invalid choice!\n" COLOR_RESET);
                pauseScreen();
        }
    }
}

void doctorDashboard(User* doctor) {
    int choice;
    
    while (1) {
        clearScreen();
        printHeader("Main Menu > Doctor Dashboard");
        
        Doctor* docInfo = findDoctorByID(doctor->userID);
        printf("Welcome, Dr. " COLOR_BRIGHT_BLUE "%s\n" COLOR_RESET, docInfo ? docInfo->name : doctor->username);
        printf("Wallet Balance: " COLOR_YELLOW "$%.2f\n\n" COLOR_RESET, doctor->walletBalance);
        
        printf("1. View Appointment Queue\n");
        printf("2. Read Symptoms\n");
        printf("3. Write Diagnosis & Set Fee\n");
        printf("4. View My Earnings\n");
        printf("5. Manage My Schedule\n");
        printf("0. Logout\n\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                viewAppointmentQueue(doctor->userID);
                pauseScreen();
                break;
            case 2:
                readSymptoms(doctor->userID);
                break;
            case 3:
                writeDiagnosisReport(doctor->userID);
                break;
            case 4:
                viewDoctorEarnings(doctor->userID);
                pauseScreen();
                break;
            case 5:
                manageDoctorSchedule(doctor->userID);
                break;
            case 0:
                saveAllData();
                return;
            default:
                printf(COLOR_BRIGHT_RED "Invalid choice!\n" COLOR_RESET);
                pauseScreen();
        }
    }
}

// ============================================================================
// PET OWNER FUNCTIONS
// ============================================================================

void bookAppointment(char* ownerID) {
    clearScreen();
    printHeader("Main Menu > Pet Owner Dashboard > Book Appointment");
    
    // Show active doctors
    printf("Available Doctors:\n");
    printf("%-10s %-30s %-20s\n", "Doctor ID", "Name", "Specialization");
    printf("--------------------------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].isActive) {
            printf("%-10s %-30s %-20s\n",
                   doctors[i].doctorID,
                   doctors[i].name,
                   doctors[i].specialization);
            found++;
        }
    }
    
    if (found == 0) {
        printf("No doctors available.\n");
        pauseScreen();
        return;
    }
    
    char doctorID[20];
    printf("\nEnter Doctor ID (or 0 to cancel): ");
    scanf("%s", doctorID);
    clearInputBuffer();
    
    if (strcmp(doctorID, "0") == 0) return;
    
    Doctor* doc = findDoctorByID(doctorID);
    if (doc == NULL || !doc->isActive) {
        printf(COLOR_BRIGHT_RED "Invalid doctor!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    char date[11];
    printf("Enter Date (YYYY-MM-DD): ");
    scanf("%s", date);
    clearInputBuffer();
    
    if (!isValidDate(date)) {
        printf(COLOR_BRIGHT_RED "Invalid date!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    // Check if date is in the future
    char currentDate[11];
    getCurrentDate(currentDate);
    if (compareDates(date, currentDate) < 0) {
        printf("Cannot book appointments for past dates!\n");
        pauseScreen();
        return;
    }
    
    // Show available slots for that date
    printf("\nAvailable Slots:\n");
    printf("-----------------------------\n");
    
    int slotCount = 0;
    char availableSlots[100][6];
    
    for (int i = 0; i < scheduleCount; i++) {
        if (strcmp(schedules[i].doctorID, doctorID) == 0 &&
            strcmp(schedules[i].date, date) == 0 &&
            !schedules[i].isBooked) {
            printf("%d. %s\n", slotCount + 1, schedules[i].timeSlot);
            strcpy(availableSlots[slotCount], schedules[i].timeSlot);
            slotCount++;
        }
    }
    
    if (slotCount == 0) {
        printf("No available slots for this date.\n");
        pauseScreen();
        return;
    }
    
    int slotChoice;
    printf("\nSelect slot number (or 0 to cancel): ");
    if (scanf("%d", &slotChoice) != 1 || slotChoice < 0 || slotChoice > slotCount) {
        clearInputBuffer();
        printf(COLOR_BRIGHT_RED "Invalid choice!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    clearInputBuffer();
    
    if (slotChoice == 0) return;
    
    Appointment newAppt;
    generateAppointmentID(newAppt.appointmentID);
    strcpy(newAppt.ownerID, ownerID);
    strcpy(newAppt.doctorID, doctorID);
    strcpy(newAppt.date, date);
    strcpy(newAppt.timeSlot, availableSlots[slotChoice - 1]);
    strcpy(newAppt.status, "PENDING");
    
    printf("\nEnter Pet Name: ");
    fgets(newAppt.petName, sizeof(newAppt.petName), stdin);
    trimNewline(newAppt.petName);
    
    printf("Enter Symptoms:\n");
    fgets(newAppt.symptoms, sizeof(newAppt.symptoms), stdin);
    trimNewline(newAppt.symptoms);
    
    appointments[appointmentCount++] = newAppt;
    bookSlot(doctorID, date, availableSlots[slotChoice - 1]);
    saveAppointments();
    
    printf(COLOR_BRIGHT_GREEN "\nAppointment booked successfully!\n" COLOR_RESET);
    printf(COLOR_BLUE "Appointment ID: " COLOR_RESET COLOR_BRIGHT_YELLOW "%s\n" COLOR_RESET, newAppt.appointmentID);
    pauseScreen();
}

void viewMyAppointments(char* ownerID) {
    clearScreen();
    printHeader("Main Menu > Pet Owner Dashboard > My Appointments");
    
    printf("%-10s %-10s %-15s %-12s %-8s %-15s\n",
           "Appt ID", "Doctor ID", "Pet Name", "Date", "Time", "Status");
    printf("----------------------------------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < appointmentCount; i++) {
        if (strcmp(appointments[i].ownerID, ownerID) == 0) {
            printf("%-10s %-10s %-15s %-12s %-8s %-15s\n",
                   appointments[i].appointmentID,
                   appointments[i].doctorID,
                   appointments[i].petName,
                   appointments[i].date,
                   appointments[i].timeSlot,
                   appointments[i].status);
            found++;
        }
    }
    
    if (found == 0) {
        printf("No appointments found.\n");
    }
}

void unlockDiagnosisReport(char* ownerID) {
    clearScreen();
    printHeader("Main Menu > Pet Owner Dashboard > Unlock Diagnosis");
    
    // Show diagnosed appointments
    printf("Diagnosed Appointments:\n");
    printf("%-10s %-15s %-12s %-15s\n", "Appt ID", "Pet Name", "Date", "Status");
    printf("------------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < appointmentCount; i++) {
        if (strcmp(appointments[i].ownerID, ownerID) == 0 &&
            strcmp(appointments[i].status, "DIAGNOSED") == 0) {
            printf("%-10s %-15s %-12s %-15s\n",
                   appointments[i].appointmentID,
                   appointments[i].petName,
                   appointments[i].date,
                   "Ready to Unlock");
            found++;
        }
    }
    
    if (found == 0) {
        printf("No diagnosed appointments to unlock.\n");
        pauseScreen();
        return;
    }
    
    char apptID[20];
    printf("\nEnter Appointment ID to unlock (or 0 to cancel): ");
    scanf("%s", apptID);
    clearInputBuffer();
    
    if (strcmp(apptID, "0") == 0) return;
    
    Appointment* appt = findAppointmentByID(apptID);
    if (appt == NULL || strcmp(appt->ownerID, ownerID) != 0 ||
        strcmp(appt->status, "DIAGNOSED") != 0) {
        printf(COLOR_BRIGHT_RED "Invalid appointment!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    Diagnosis* diag = findDiagnosisByAppointmentID(apptID);
    if (diag == NULL) {
        printf("Diagnosis not found!\n");
        pauseScreen();
        return;
    }
    
    if (diag->isUnlocked) {
        printf("\nDiagnosis Report (Already Unlocked):\n");
        printf("=====================================\n");
        printf("%s\n", diag->report);
        pauseScreen();
        return;
    }
    
    printf("\nFee to unlock: $%.2f\n", diag->fee);
    
    User* owner = findUserByID(ownerID);
    printf("Your wallet balance: $%.2f\n", owner->walletBalance);
    
    if (owner->walletBalance < diag->fee) {
        printf(COLOR_BRIGHT_RED "\nInsufficient balance!" COLOR_RESET " Please recharge your wallet.\n");
        pauseScreen();
        return;
    }
    
    char confirm;
    printf("\nProceed with payment? (y/n): ");
    scanf(" %c", &confirm);
    clearInputBuffer();
    
    if (confirm != 'y' && confirm != 'Y') {
        printf("Payment cancelled.\n");
        pauseScreen();
        return;
    }
    
    processPayment(ownerID, appt->doctorID, diag->fee);
    diag->isUnlocked = 1;
    strcpy(appt->status, "PAID");
    
    saveDiagnoses();
    saveAppointments();
    
    printf("\n=== Diagnosis Report ===\n");
    printf("%s\n", diag->report);
    pauseScreen();
}

void rechargeWallet(char* ownerID) {
    clearScreen();
    printHeader("Main Menu > Pet Owner Dashboard > Recharge Wallet");
    
    User* owner = findUserByID(ownerID);
    printf("Current Balance: $%.2f\n\n", owner->walletBalance);
    
    float amount;
    printf("Enter amount to recharge: $");
    if (scanf("%f", &amount) != 1 || amount <= 0) {
        clearInputBuffer();
        printf(COLOR_BRIGHT_RED "Invalid amount!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    clearInputBuffer();
    
    owner->walletBalance += amount;
    
    // Create transaction record
    Transaction newTrans;
    generateTransactionID(newTrans.transactionID);
    strcpy(newTrans.ownerID, ownerID);
    strcpy(newTrans.doctorID, "NULL");
    newTrans.amount = amount;
    newTrans.commission = 0.0;
    getCurrentDate(newTrans.date);
    strcpy(newTrans.type, "RECHARGE");
    
    transactions[transactionCount++] = newTrans;
    
    saveUsers();
    saveTransactions();
    
    printf(COLOR_BRIGHT_GREEN "\nWallet recharged successfully!\n" COLOR_RESET);
    printf(COLOR_BLUE "New balance: " COLOR_RESET COLOR_YELLOW "$%.2f\n" COLOR_RESET, owner->walletBalance);
    pauseScreen();
}

void viewMyTransactions(char* ownerID) {
    clearScreen();
    printHeader("Main Menu > Pet Owner Dashboard > My Transactions");
    
    printf("%-10s %-10s %-12s %-15s\n", "Trans ID", "Amount", "Date", "Type");
    printf("-------------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].ownerID, ownerID) == 0) {
            printf("%-10s $%-9.2f %-12s %-15s\n",
                   transactions[i].transactionID,
                   transactions[i].amount,
                   transactions[i].date,
                   transactions[i].type);
            found++;
        }
    }
    
    if (found == 0) {
        printf("No transactions found.\n");
    }
}

void petOwnerDashboard(User* owner) {
    int choice;
    
    while (1) {
        clearScreen();
        printHeader("Main Menu > Pet Owner Dashboard");
        
        printf("Welcome, %s\n", owner->username);
        printf("Wallet Balance: $%.2f\n\n", owner->walletBalance);
        
        printf("1. Book Appointment\n");
        printf("2. View My Appointments\n");
        printf("3. Unlock Diagnosis Report\n");
        printf("4. Recharge Wallet\n");
        printf("5. View My Transactions\n");
        printf("0. Logout\n\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                bookAppointment(owner->userID);
                break;
            case 2:
                viewMyAppointments(owner->userID);
                pauseScreen();
                break;
            case 3:
                unlockDiagnosisReport(owner->userID);
                break;
            case 4:
                rechargeWallet(owner->userID);
                break;
            case 5:
                viewMyTransactions(owner->userID);
                pauseScreen();
                break;
            case 0:
                saveAllData();
                return;
            default:
                printf(COLOR_BRIGHT_RED "Invalid choice!\n" COLOR_RESET);
                pauseScreen();
        }
    }
}

// ============================================================================
// FORGOT PASSWORD FUNCTION
// ============================================================================

void forgotPassword() {
    clearScreen();
    printHeader("Forgot Password");
    
    char username[50];
    printf("Enter your username: ");
    fgets(username, sizeof(username), stdin);
    trimNewline(username);
    
    User* user = NULL;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            user = &users[i];
            break;
        }
    }
    
    if (user == NULL) {
        printf(COLOR_BRIGHT_RED "\nUsername not found!\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    // Exclude admin from password recovery
    if (strcmp(user->username, "admin") == 0) {
        printf(COLOR_BRIGHT_RED "\nPassword recovery is not available for admin accounts!\n" COLOR_RESET);
        printf(COLOR_CYAN "Please contact system administrator for assistance.\n" COLOR_RESET);
        pauseScreen();
        return;
    }
    
    printf(COLOR_BLUE "\nUser found: " COLOR_RESET "%s (ID: %s)\n", user->username, user->userID);
    printf(COLOR_YELLOW "\nYour password is: " COLOR_RESET "%s\n", user->password);
    printf(COLOR_CYAN "\nTip: Please save it somewhere safe!\n" COLOR_RESET);
    pauseScreen();
}

// ============================================================================
// REGISTRATION MENU
// ============================================================================

void registrationMenu() {
    int choice;
    
    while (1) {
        clearScreen();
        printHeader("Registration");
        
        printf(COLOR_BRIGHT_CYAN "Register as:\n\n" COLOR_RESET);
        printf("1. Pet Owner\n");
        printf("2. Doctor\n");
        printf("0. Back to Login\n\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                registerUser("OWNER");
                return;
            case 2:
                registerUser("DOCTOR");
                return;
            case 0:
                return;
            default:
                printf(COLOR_BRIGHT_RED "Invalid choice!\n" COLOR_RESET);
                pauseScreen();
        }
    }
}

// ============================================================================
// MAIN FUNCTION
// ============================================================================

int main() {
    loadAllData();
    
    int mainChoice;
    
    while (1) {
        clearScreen();
        printHeader("VetHMS Login");
        
        printf(COLOR_BRIGHT_CYAN "Welcome to VetHMS - Veterinary Hospital Management System\n\n" COLOR_RESET);
        printf("1. Login\n");
        printf("2. Register\n");
        printf("3. Forgot Password\n");
        printf("0. Exit\n\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &mainChoice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch (mainChoice) {
            case 1:
                smartLogin();
                break;
            case 2:
                registrationMenu();
                break;
            case 3:
                forgotPassword();
                break;
            case 0:
                saveAllData();
                printf(COLOR_BRIGHT_CYAN "\nThank you for using VetHMS!\n" COLOR_RESET);
                return 0;
            default:
                printf(COLOR_BRIGHT_RED "Invalid choice!\n" COLOR_RESET);
                pauseScreen();
        }
    }
    
    return 0;
}
