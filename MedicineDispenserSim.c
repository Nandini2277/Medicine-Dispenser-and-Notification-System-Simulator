#include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include <time.h>
 struct Medicine {
    char name[50];
    char time[20];   // e.g., "morning", "afternoon", "night"
    char dose[20];
    int priority;    // 1 = high, 2 = medium, 3 = low
    struct Medicine *next;
 };
 struct Medicine *front = NULL, *rear = NULL;
 // Function to get current time for logging
 void getCurrentTime(char *timeStr) {
    time_t rawTime;
    struct tm *timeInfo;
    time(&rawTime);
    timeInfo = localtime(&rawTime);
    strftime(timeStr, 30, "%Y-%m-%d %H:%M:%S", timeInfo);
 }
 // Enqueue medicine
 void enqueue(char name[], char time[], char dose[], int priority) {
    struct Medicine newMed = (struct Medicine)malloc(sizeof(struct Medicine));
    if (newMed == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    strcpy(newMed->name, name);
    strcpy(newMed->time, time);
    strcpy(newMed->dose, dose);
    newMed->priority = priority;
    newMed->next = NULL;
    if (rear == NULL) {
        front = rear = newMed;
    } else {
        rear->next = newMed;
        rear = newMed;
    }
    printf("
 ✓
 Added: %s (%s) for %s - Priority: %s\n",
           name, dose, time,
           priority == 1 ? "High" : priority == 2 ? "Medium" : "Low");
 }
 // Dequeue medicine
 void dequeue() {
    if (front == NULL) {
        printf("No medicines left in queue.\n");
        return;
    }
    struct Medicine *temp = front;
    front = front->next;
    free(temp);
    if (front == NULL) rear = NULL;
 }
    strcpy(newMed->name, name);
    strcpy(newMed->time, time);
    strcpy(newMed->dose, dose);
    newMed->priority = priority;
    newMed->next = NULL;
    if (rear == NULL) {
        front = rear = newMed;
    } else {
        rear->next = newMed;
        rear = newMed;
    }
    printf("
 ✓
 Added: %s (%s) for %s - Priority: %s\n",
           name, dose, time,
           priority == 1 ? "High" : priority == 2 ? "Medium" : "Low");
 }
 // Dequeue medicine
 void dequeue() {
    if (front == NULL) {
        printf("No medicines left in queue.\n");
        return;
    }
    struct Medicine *temp = front;
    front = front->next;
    free(temp);
    if (front == NULL) rear = NULL;
 }
// Display all pending medicines
 void displayPending() {
    if (front == NULL) {
        printf("\nNo pending medicines.\n");
        return;
    }
    printf("\nPending Medicines:\n");
    printf("---------------------------------------------------\n");
    struct Medicine *current = front;
    int count = 1;
    while (current != NULL) {
        printf("%d. %s (%s) - %s [Priority: %s]\n",
               count++, current->name, current->dose, current->time,
               current->priority == 1 ? "High" : current->priority == 2 ? "Medium" : "Low");
        current = current->next;
    }
    printf("---------------------------------------------------\n");
 }
 // Display next medicine reminder
 void reminder() {
    if (front == NULL) {
        printf("\nAll medicines taken for today!\n");
        return;
    }
 char currentTime[30];
    getCurrentTime(currentTime);
    printf("\nMEDICINE REMINDER\n");
    printf("---------------------------------------------------\n");
    printf("Time: %s\n", currentTime);
    printf("Take: %s (%s)\n", front->name, front->dose);
    printf("Scheduled for: %s\n", front->time);
    printf("Priority: %s\n", front->priority == 1 ? "High" : front->priority == 2 ? "Medium" : "Low");
    printf("---------------------------------------------------\n");
 printf("\nOptions:\n");
    printf("1 - Taken\n");
    printf("2 - Skip for now (will remind later)\n");
    printf("3 - View all pending medicines\n");
    printf("4 - Exit\n");
    printf("\nEnter your choice (1-4): ");
    int choice;
    while (scanf("%d", &choice) != 1 || choice < 1 || choice > 4) {
        printf("Invalid input. Please enter 1, 2, 3, or 4: ");
        // Clear input buffer
        while (getchar() != '\n');
    }
    switch (choice) {
        case 1:
            printf("Marked as taken: %s\n", front->name);
            dequeue();
            break;
        case 2:
            printf("Skipped: %s - Will remind again later.\n", front->name);
            // Re-add at end with same priority
            enqueue(front->name, front->time, front->dose, front->priority);
            dequeue();
            break;
        case 3:
            displayPending();
            printf("\nPress Enter to continue...");
            getchar(); // consume newline
            getchar(); // wait for Enter
            break;
        case 4:
            printf("Exiting Medicine Reminder System. Stay healthy!\n");
            exit(0);
    }
 }
// Input validation for priority
 int getPriority() {
     int priority;
     printf("Enter priority (1-High, 2-Medium, 3-Low): ");
     while (scanf("%d", &priority) != 1 || priority < 1 || priority > 3) {
         printf("Invalid priority. Please enter 1, 2, or 3: ");
         while (getchar() != '\n'); // clear input buffer
     }
     return priority;
 }
 // Input validation for time
 void getTimeInput(char *time) {
    printf("Enter time (morning/afternoon/evening/night): ");
    scanf("%s", time);
    // Convert to lowercase for consistency
    for (int i = 0; time[i]; i++) {
        if (time[i] >= 'A' && time[i] <= 'Z') {
            time[i] = time[i] + 32;
        }
    }
    // Validate time input
    while (strcmp(time, "morning") != 0 && strcmp(time, "afternoon") != 0 &&
           strcmp(time, "evening") != 0 && strcmp(time, "night") != 0) {
        printf("Invalid time. Please enter morning, afternoon, evening, or night: ");
        scanf("%s", time);
        for (int i = 0; time[i]; i++) {
            if (time[i] >= 'A' && time[i] <= 'Z') {
                time[i] = time[i] + 32;
            }
        }
    }
 }
 // Free all allocated memory
 void cleanup() {
 while (front != NULL) {
 struct Medicine *temp = front;
 front = front->next;
 free(temp);
 }
 rear = NULL;
 }
 int main() {
    int n;
    char name[50], time[20], dose[20];
    printf("MEDICINE REMINDER SYSTEM\n");
    printf("---------------------------------------------------\n");
    printf("Blind-Friendly & Enhanced Features\n");
    printf("---------------------------------------------------\n\n");
    printf("Enter number of medicines to schedule: ");
    while (scanf("%d", &n) != 1 || n <= 0) {
        printf("Please enter a valid positive number: ");
        while (getchar() != '\n'); // clear input buffer
    }
    printf("\nAdding medicines to your schedule:\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("\nMedicine %d of %d:\n", i + 1, n);
        printf("Enter medicine name: ");
        scanf("%s", name);
        getTimeInput(time);
        printf("Enter dose (e.g., 500mg, 2 tablets): ");
        scanf("%s", dose);
        int priority = getPriority();
        enqueue(name, time, dose, priority);
    }
    printf("\nStarting reminder system...\n");
    printf("---------------------------------------------------\n");
    // Simulate reminders
    while (front != NULL) {
        reminder();
        printf("\n"); // Add spacing between reminders
    }
    printf("\nAll medicines completed! Remember to stay consistent with your medication schedule.\n");
    // Cleanup memory
    cleanup();
    return 0;
 }
