#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_DESC_LEN 256
#define FILENAME "todos.csv"

// Structure for a single to-do item
typedef struct {
    char description[MAX_DESC_LEN];
    int completed; // 0 for not completed, 1 for completed
} TodoItem;

// Global array to hold tasks
TodoItem tasks[MAX_TASKS];
int taskCount = 0;

// Function Prototypes
void addTask();
void viewTasks();
void markTaskComplete();
void deleteTask();
void saveTasksToFile();
void loadTasksFromFile();
void clearInputBuffer();

int main() {
    int choice;
    loadTasksFromFile(); // Load tasks from file at startup

    while (1) {
        printf("\n--- C To-Do List Application ---\n");
        printf("1. Add a new task\n");
        printf("2. View all tasks\n");
        printf("3. Mark a task as complete\n");
        printf("4. Delete a task\n");
        printf("5. Save and Exit\n");
        printf("----------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer(); // Consume the newline character

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: markTaskComplete(); break;
            case 4: deleteTask(); break;
            case 5:
                saveTasksToFile();
                printf("Tasks saved. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void addTask() {
    if (taskCount >= MAX_TASKS) {
        printf("Task list is full!\n");
        return;
    }
    printf("Enter task description: ");
    fgets(tasks[taskCount].description, MAX_DESC_LEN, stdin);
    // Remove trailing newline character from fgets
    tasks[taskCount].description[strcspn(tasks[taskCount].description, "\n")] = 0;
    tasks[taskCount].completed = 0; // New tasks are not completed
    taskCount++;
    printf("Task added successfully!\n");
}

void viewTasks() {
    if (taskCount == 0) {
        printf("\nNo tasks to display.\n");
        return;
    }
    printf("\n--- Your To-Do List ---\n");
    for (int i = 0; i < taskCount; i++) {
        // Print status ([X] for complete, [ ] for incomplete)
        printf("%d. [%c] %s\n", i + 1, (tasks[i].completed ? 'X' : ' '), tasks[i].description);
    }
    printf("------------------------\n");
}

void markTaskComplete() {
    int taskNum;
    if (taskCount == 0) {
        printf("No tasks to mark.\n");
        return;
    }
    viewTasks();
    printf("Enter the task number to mark as complete: ");
    if (scanf("%d", &taskNum) != 1 || taskNum < 1 || taskNum > taskCount) {
        printf("Invalid task number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    tasks[taskNum - 1].completed = 1;
    printf("Task %d marked as complete.\n", taskNum);
}

void deleteTask() {
    int taskNum;
    if (taskCount == 0) {
        printf("No tasks to delete.\n");
        return;
    }
    viewTasks();
    printf("Enter the task number to delete: ");
    if (scanf("%d", &taskNum) != 1 || taskNum < 1 || taskNum > taskCount) {
        printf("Invalid task number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    // Shift elements to the left to fill the gap
    for (int i = taskNum - 1; i < taskCount - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    taskCount--;
    printf("Task %d deleted successfully.\n", taskNum);
}

void saveTasksToFile() {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Error: Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < taskCount; i++) {
        fprintf(file, "%d,%s\n", tasks[i].completed, tasks[i].description);
    }
    fclose(file);
}

void loadTasksFromFile() {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        // File doesn't exist yet, which is normal on first run
        return;
    }
    while (taskCount < MAX_TASKS && 
           fscanf(file, "%d,%255[^\n]\n", &tasks[taskCount].completed, tasks[taskCount].description) == 2) {
        taskCount++;
    }
    fclose(file);
}