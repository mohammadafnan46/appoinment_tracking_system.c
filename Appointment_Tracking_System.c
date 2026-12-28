#include <stdio.h>
#include <string.h>

struct Date {
    int day, month, year;
};

struct Time {
    int hour, minute;
};

struct Appointment {
    int patientID;
    char name[50];
    char doctor[50];
    struct Date date;
    struct Time time;
    char status[20];
};

int main() {
    struct Appointment a[50];
    struct Appointment *ptr;
    int n, i, choice;

    printf("Enter number of appointments: ");
    scanf("%d", &n);

    if (n < 1 || n > 50) {
        printf("Invalid number of appointments!\n");
        return 1;
    }

    // Enter appointment details
    for (i = 0; i < n; i++) {
        printf("\nAppointment %d\n", i + 1);

        printf("Patient ID: ");
        scanf("%d", &a[i].patientID);

        printf("Patient Name: ");
        scanf(" %49[^\n]", a[i].name);

        printf("Doctor/Department: ");
        scanf(" %49[^\n]", a[i].doctor);

        printf("Enter Date (DD MM YYYY): ");
        scanf("%d %d %d",
              &a[i].date.day,
              &a[i].date.month,
              &a[i].date.year);

        printf("Enter Time (HH MM): ");
        scanf("%d %d",
              &a[i].time.hour,
              &a[i].time.minute);

        strcpy(a[i].status, "Scheduled");
    }

    // Modify appointment status using a structure pointer
    printf("\nEnter appointment number to update: ");
    scanf("%d", &choice);

    if (choice >= 1 && choice <= n) {
        ptr = &a[choice - 1];

        printf("Enter new status (Completed/Cancelled): ");
        scanf(" %19s", ptr->status);
    } else {
        printf("Invalid appointment number!\n");
    }

    // Save appointments to a file
    FILE *fp = fopen("appointments.txt", "w");

    if (fp == NULL) {
        printf("File opening error!\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        fprintf(fp, "%d\n%s\n%s\n%d %d %d\n%d %d\n%s\n",
                a[i].patientID,
                a[i].name,
                a[i].doctor,
                a[i].date.day,
                a[i].date.month,
                a[i].date.year,
                a[i].time.hour,
                a[i].time.minute,
                a[i].status);
    }

    fclose(fp);
    printf("\nAppointments saved successfully!\n");

    // Load appointments from the file
    fp = fopen("appointments.txt", "r");

    if (fp == NULL) {
        printf("File reading error!\n");
        return 1;
    }

    printf("\n--- Daily Appointment Schedule ---\n");

    for (i = 0; i < n; i++) {
        if (fscanf(fp, "%d\n", &a[i].patientID) != 1 ||
            fgets(a[i].name, sizeof(a[i].name), fp) == NULL ||
            fgets(a[i].doctor, sizeof(a[i].doctor), fp) == NULL) {
            printf("Error reading appointment data!\n");
            fclose(fp);
            return 1;
        }

        a[i].name[strcspn(a[i].name, "\n")] = '\0';
        a[i].doctor[strcspn(a[i].doctor, "\n")] = '\0';

        if (fscanf(fp, "%d %d %d",
                   &a[i].date.day,
                   &a[i].date.month,
                   &a[i].date.year) != 3 ||
            fscanf(fp, "%d %d",
                   &a[i].time.hour,
                   &a[i].time.minute) != 2 ||
            fscanf(fp, "%19s", a[i].status) != 1) {
            printf("Error reading appointment data!\n");
            fclose(fp);
            return 1;
        }

        printf("\nPatient ID: %d", a[i].patientID);
        printf("\nName: %s", a[i].name);
        printf("\nDoctor: %s", a[i].doctor);
        printf("\nDate: %02d-%02d-%04d",
               a[i].date.day,
               a[i].date.month,
               a[i].date.year);
        printf("\nTime: %02d:%02d",
               a[i].time.hour,
               a[i].time.minute);
        printf("\nStatus: %s\n", a[i].status);
    }

    fclose(fp);
    return 0;
}
