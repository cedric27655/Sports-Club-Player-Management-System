/*
 * ============================================================================
 * Student Name : Ndagijimana Cedric
 * Student ID   : 27655
 * Course Code  : INSY 8321
 * Course Name  : Data Structures and Algorithms
 * Project Topic: Sports Club Player Management System
 * Language     : C (Console-Based Application for Code::Blocks)
 * ============================================================================
 * Description:
 *   An integrated, menu-driven Sports Club Player Management System that
 *   demonstrates five core Data Structures and Algorithms components:
 *     1. Arrays            - Main player record management (CRUD)
 *     2. Singly Linked List- Dynamic active player management
 *     3. Queue (FIFO)      - Player registration request processing
 *     4. Search & Sort     - Linear Search, Binary Search, and Bubble Sort
 *     5. Stack (LIFO)      - Modification history and Undo functionality
 *     6. File Handling     - Saving and loading player records (players.txt)
 * ============================================================================
 */

/* ============================================================================
 * 1. HEADER FILES
 * ============================================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * 2. #DEFINE CONSTANTS
 * ============================================================================ */
#define MAX_PLAYERS 50
#define MAX_QUEUE   30
#define MAX_STACK   50
#define DATA_FILE   "players.txt"

#define MIN_AGE     15
#define MAX_AGE     50
#define MIN_JERSEY  1
#define MAX_JERSEY  99

/* ============================================================================
 * 3. STRUCTURE DEFINITIONS
 * ============================================================================ */

/* Structure to store a single football player's complete record */
typedef struct {
    int playerID;
    char firstName[50];
    char lastName[50];
    int age;
    char gender[15];
    char position[25];
    int jerseyNumber;
    char nationality[50];
    double monthlySalary;
    char teamName[50];
} Player;

/* Singly Linked List Node structure for Active Player Management (Question 2) */
typedef struct PlayerNode {
    Player data;
    struct PlayerNode *next; /* Pointer to the next node in the linked list */
} PlayerNode;

/* Structure to represent a player registration request (Question 3) */
typedef struct {
    int requestID;
    char firstName[50];
    char lastName[50];
    int age;
    char gender[15];
    char position[25];
    int jerseyNumber;
    char nationality[50];
    double expectedSalary;
    char teamName[50];
} RegistrationRequest;

/* Array-based Circular Queue structure using front, rear, and count */
typedef struct {
    RegistrationRequest requests[MAX_QUEUE];
    int front;
    int rear;
    int count;
} RequestQueue;

/* Structure to store one modification record for Undo history (Question 5) */
typedef struct {
    Player previousRecord;
    char operationType[15]; /* "UPDATE" or "DELETE" */
} HistoryEntry;

/* Array-based Stack structure for Modification History */
typedef struct {
    HistoryEntry entries[MAX_STACK];
    int top;
} HistoryStack;

/* ============================================================================
 * 4. GLOBAL VARIABLES
 * ============================================================================ */

/* Question 1: Array storage and counter for club players */
Player playerArray[MAX_PLAYERS];
int playerCount = 0;

/* Question 2: Head pointer for the singly linked list (initialized to NULL) */
PlayerNode *head = NULL;

/* Question 3: Queue for player registration requests */
RequestQueue registrationQueue = { .front = 0, .rear = -1, .count = 0 };
int nextRequestID = 1;

/* Question 5: Stack for modification history and undo */
HistoryStack historyStack = { .top = -1 };

/* ============================================================================
 * 5. FUNCTION DECLARATIONS
 * ============================================================================ */

/* Menu functions */
void displayMainMenu(void);
void arrayMenu(void);
void linkedListMenu(void);
void queueMenu(void);
void searchSortMenu(void);
void stackMenu(void);
void fileMenu(void);

/* Input validation and display helper functions */
void clearInputBuffer(void);
int readInt(const char *prompt);
double readDouble(const char *prompt);
void readNonEmptyString(const char *prompt, char *buffer, int maxSize);
int readValidAge(void);
int readValidJerseyNumber(void);
double readValidSalary(void);
void selectGender(char *genderOut);
void selectPosition(char *positionOut);
void readPlayerDetails(Player *player);
void printPlayerDetails(const Player *p);
void printPlayerTableHeader(void);
void printPlayerTableRow(const Player *p);
int findPlayerIndexByID(int id);

/* Question 1: Array functions */
void addPlayer(void);
void displayPlayers(void);
void searchPlayerByID(void);
void updatePlayer(void);
void deletePlayer(void);

/* Question 2: Linked List functions */
int isDuplicateLinkedListID(int id);
void insertPlayerAtBeginning(void);
void insertPlayerAtEnd(void);
void searchLinkedListPlayer(void);
void updateLinkedListPlayer(void);
void deleteLinkedListPlayer(void);
void displayLinkedList(void);
int countLinkedListPlayers(void);
void freeLinkedList(void);

/* Question 3: Queue functions */
int isQueueEmpty(void);
int isQueueFull(void);
void enqueueRequest(void);
void dequeueRequest(void);
void displayPendingRequests(void);
void demonstrateQueueFIFO(void);

/* Question 4: Searching and Sorting functions */
void linearSearchPlayer(void);
void sortPlayersByIDAscending(void);
void binarySearchPlayer(void);
void bubbleSortPlayers(void);

/* Question 5: Stack functions */
int isStackEmpty(void);
int isStackFull(void);
void pushHistory(Player previousRecord, const char *operationType);
int popHistory(HistoryEntry *removedEntry);
void undoLastModification(void);
void displayModificationHistory(void);

/* File Handling functions */
void savePlayersToFile(void);
void loadPlayersFromFile(void);

/* ============================================================================
 * 6. MAIN FUNCTION
 * ============================================================================ */
int main(void) {
    int choice;

    printf("====================================================\n");
    printf("   INITIALIZING SPORTS CLUB PLAYER MANAGEMENT SYSTEM\n");
    printf("====================================================\n");

    /* Automatically load previously saved records on startup */
    loadPlayersFromFile();

    do {
        displayMainMenu();
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                arrayMenu();
                break;
            case 2:
                linkedListMenu();
                break;
            case 3:
                queueMenu();
                break;
            case 4:
                searchSortMenu();
                break;
            case 5:
                stackMenu();
                break;
            case 6:
                fileMenu();
                break;
            case 0:
                /* Release all dynamically allocated linked list nodes before exit */
                freeLinkedList();
                printf("\nThank you for using the Sports Club Player Management System.\n");
                printf("All dynamically allocated memory has been freed. Goodbye!\n");
                break;
            default:
                printf("\nInvalid menu choice! Please select an option from 0 to 6.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

/* Displays the main navigation menu */
void displayMainMenu(void) {
    printf("\n=========================================\n");
    printf("   SPORTS CLUB PLAYER MANAGEMENT SYSTEM\n");
    printf("=========================================\n\n");
    printf("Student: Ndagijimana Cedric\n");
    printf("Student ID: 27655\n\n");
    printf("1. Player Management (Arrays)\n");
    printf("2. Active Player Management (Linked Lists)\n");
    printf("3. Player Registration Requests (Queue)\n");
    printf("4. Player Searching and Sorting\n");
    printf("5. Player Modification History (Stack)\n");
    printf("6. Save and Load Player Records\n");
    printf("0. Exit System\n\n");
    printf("=========================================\n");
}

/* Submenu for Question 1: Array Operations */
void arrayMenu(void) {
    int choice;
    do {
        printf("\n--- PLAYER MANAGEMENT (ARRAYS) ---\n");
        printf("1. Register New Player\n");
        printf("2. Display All Registered Players\n");
        printf("3. Search Player by ID\n");
        printf("4. Update Player Information\n");
        printf("5. Delete Player Record\n");
        printf("0. Return to Main Menu\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addPlayer(); break;
            case 2: displayPlayers(); break;
            case 3: searchPlayerByID(); break;
            case 4: updatePlayer(); break;
            case 5: deletePlayer(); break;
            case 0: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid choice! Please enter 0 to 5.\n"); break;
        }
    } while (choice != 0);
}

/* Submenu for Question 2: Singly Linked List Operations */
void linkedListMenu(void) {
    int choice;
    do {
        printf("\n--- ACTIVE PLAYER MANAGEMENT (SINGLY LINKED LIST) ---\n");
        printf("1. Insert Active Player at Beginning\n");
        printf("2. Insert Active Player at End\n");
        printf("3. Search Active Player by ID\n");
        printf("4. Update Active Player by ID\n");
        printf("5. Delete Active Player by ID\n");
        printf("6. Display All Active Players\n");
        printf("7. Count Total Active Players\n");
        printf("0. Return to Main Menu\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: insertPlayerAtBeginning(); break;
            case 2: insertPlayerAtEnd(); break;
            case 3: searchLinkedListPlayer(); break;
            case 4: updateLinkedListPlayer(); break;
            case 5: deleteLinkedListPlayer(); break;
            case 6: displayLinkedList(); break;
            case 7:
                printf("\nTotal active players in the linked list: %d\n", countLinkedListPlayers());
                break;
            case 0: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid choice! Please enter 0 to 7.\n"); break;
        }
    } while (choice != 0);
}

/* Submenu for Question 3: Queue Operations */
void queueMenu(void) {
    int choice;
    do {
        printf("\n--- PLAYER REGISTRATION REQUESTS (QUEUE - FIFO) ---\n");
        printf("1. Enqueue New Registration Request\n");
        printf("2. Dequeue (Process Oldest Request)\n");
        printf("3. Display Pending Requests\n");
        printf("4. Demonstrate FIFO with 3 Sample Requests\n");
        printf("0. Return to Main Menu\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: enqueueRequest(); break;
            case 2: dequeueRequest(); break;
            case 3: displayPendingRequests(); break;
            case 4: demonstrateQueueFIFO(); break;
            case 0: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid choice! Please enter 0 to 4.\n"); break;
        }
    } while (choice != 0);
}

/* Submenu for Question 4: Searching and Sorting Algorithms */
void searchSortMenu(void) {
    int choice;
    do {
        printf("\n--- PLAYER SEARCHING AND SORTING ---\n");
        printf("1. Linear Search by Player ID\n");
        printf("2. Binary Search by Player ID\n");
        printf("3. Bubble Sort by Monthly Salary\n");
        printf("0. Return to Main Menu\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: linearSearchPlayer(); break;
            case 2: binarySearchPlayer(); break;
            case 3: bubbleSortPlayers(); break;
            case 0: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid choice! Please enter 0 to 3.\n"); break;
        }
    } while (choice != 0);
}

/* Submenu for Question 5: Stack Operations */
void stackMenu(void) {
    int choice;
    HistoryEntry popped;
    do {
        printf("\n--- PLAYER MODIFICATION HISTORY (STACK - LIFO) ---\n");
        printf("1. Undo Last Modification (Restore Previous State)\n");
        printf("2. Pop Most Recent History Entry (Remove Only)\n");
        printf("3. Display Modification History (Top to Bottom)\n");
        printf("0. Return to Main Menu\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                undoLastModification();
                break;
            case 2:
                if (popHistory(&popped)) {
                    printf("\nPopped [%s] history entry for Player ID %d (%s %s).\n",
                           popped.operationType,
                           popped.previousRecord.playerID,
                           popped.previousRecord.firstName,
                           popped.previousRecord.lastName);
                } else {
                    printf("\nNothing to undo. Modification history stack is empty.\n");
                }
                break;
            case 3:
                displayModificationHistory();
                break;
            case 0:
                printf("Returning to Main Menu...\n");
                break;
            default:
                printf("Invalid choice! Please enter 0 to 3.\n");
                break;
        }
    } while (choice != 0);
}

/* Submenu for File Handling */
void fileMenu(void) {
    int choice;
    do {
        printf("\n--- SAVE AND LOAD PLAYER RECORDS ---\n");
        printf("1. Save Player Records to File (%s)\n", DATA_FILE);
        printf("2. Load Player Records from File (%s)\n", DATA_FILE);
        printf("0. Return to Main Menu\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: savePlayersToFile(); break;
            case 2: loadPlayersFromFile(); break;
            case 0: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid choice! Please enter 0 to 2.\n"); break;
        }
    } while (choice != 0);
}

/* ============================================================================
 * INPUT VALIDATION AND DISPLAY HELPER FUNCTIONS
 * ============================================================================ */

/* Clears any leftover characters from standard input until newline or EOF */
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard extra characters */
    }
}

/* Safely reads an integer from the user without crashing on letters */
int readInt(const char *prompt) {
    int value;
    int result;
    printf("%s", prompt);
    while ((result = scanf("%d", &value)) != 1) {
        if (result == EOF) {
            return 0;
        }
        printf("Invalid input! Please enter a valid number: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    return value;
}

/* Safely reads a floating-point number (double) from the user */
double readDouble(const char *prompt) {
    double value;
    int result;
    printf("%s", prompt);
    while ((result = scanf("%lf", &value)) != 1) {
        if (result == EOF) {
            return 0.0;
        }
        printf("Invalid input! Please enter a valid numeric amount: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    return value;
}

/* Safely reads a non-empty text string and prevents '|' delimiter conflicts */
void readNonEmptyString(const char *prompt, char *buffer, int maxSize) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, maxSize, stdin) == NULL) {
            buffer[0] = '\0';
            return;
        }
        /* Remove trailing newline character if present */
        buffer[strcspn(buffer, "\r\n")] = '\0';

        if (strlen(buffer) == 0) {
            printf("Input cannot be empty! Please try again.\n");
        } else if (strchr(buffer, '|') != NULL) {
            printf("Input cannot contain the '|' character! Please try again.\n");
        } else {
            break;
        }
    }
}

/* Validates player age within realistic football club bounds */
int readValidAge(void) {
    int age;
    while (1) {
        age = readInt("Enter Age (15 - 50): ");
        if (age >= MIN_AGE && age <= MAX_AGE) {
            return age;
        }
        if (feof(stdin)) {
            return MIN_AGE;
        }
        printf("Invalid age! Player age must be between %d and %d.\n", MIN_AGE, MAX_AGE);
    }
}

/* Validates jersey number within 1 to 99 */
int readValidJerseyNumber(void) {
    int jersey;
    while (1) {
        jersey = readInt("Enter Jersey Number (1 - 99): ");
        if (jersey >= MIN_JERSEY && jersey <= MAX_JERSEY) {
            return jersey;
        }
        if (feof(stdin)) {
            return MIN_JERSEY;
        }
        printf("Invalid jersey number! Must be between %d and %d.\n", MIN_JERSEY, MAX_JERSEY);
    }
}

/* Rejects negative salaries */
double readValidSalary(void) {
    double salary;
    while (1) {
        salary = readDouble("Enter Monthly Salary ($): ");
        if (salary >= 0.0) {
            return salary;
        }
        if (feof(stdin)) {
            return 0.0;
        }
        printf("Invalid salary! Monthly salary cannot be negative.\n");
    }
}

/* Lets the user select gender cleanly via validated menu choice */
void selectGender(char *genderOut) {
    int choice;
    while (1) {
        printf("Select Gender (1. Male, 2. Female): ");
        choice = readInt("");
        if (choice == 1) {
            strcpy(genderOut, "Male");
            return;
        } else if (choice == 2) {
            strcpy(genderOut, "Female");
            return;
        }
        if (feof(stdin)) {
            strcpy(genderOut, "Male");
            return;
        }
        printf("Invalid choice! Please enter 1 for Male or 2 for Female.\n");
    }
}

/* Lets the user select football position cleanly via validated menu choice */
void selectPosition(char *positionOut) {
    int choice;
    while (1) {
        printf("Select Position:\n");
        printf("  1. Goalkeeper\n");
        printf("  2. Defender\n");
        printf("  3. Midfielder\n");
        printf("  4. Forward\n");
        choice = readInt("Enter position choice (1-4): ");
        switch (choice) {
            case 1: strcpy(positionOut, "Goalkeeper"); return;
            case 2: strcpy(positionOut, "Defender"); return;
            case 3: strcpy(positionOut, "Midfielder"); return;
            case 4: strcpy(positionOut, "Forward"); return;
            default:
                if (feof(stdin)) {
                    strcpy(positionOut, "Midfielder");
                    return;
                }
                printf("Invalid position! Please choose 1 to 4.\n");
                break;
        }
    }
}

/* Reads all non-ID attributes into a Player structure */
void readPlayerDetails(Player *player) {
    readNonEmptyString("Enter First Name: ", player->firstName, sizeof(player->firstName));
    readNonEmptyString("Enter Last Name: ", player->lastName, sizeof(player->lastName));
    player->age = readValidAge();
    selectGender(player->gender);
    selectPosition(player->position);
    player->jerseyNumber = readValidJerseyNumber();
    readNonEmptyString("Enter Nationality: ", player->nationality, sizeof(player->nationality));
    player->monthlySalary = readValidSalary();
    readNonEmptyString("Enter Team Name: ", player->teamName, sizeof(player->teamName));
}

/* Prints complete details of a single player */
void printPlayerDetails(const Player *p) {
    printf("-----------------------------------------\n");
    printf("Player ID     : %d\n", p->playerID);
    printf("Full Name     : %s %s\n", p->firstName, p->lastName);
    printf("Age           : %d\n", p->age);
    printf("Gender        : %s\n", p->gender);
    printf("Position      : %s\n", p->position);
    printf("Jersey Number : #%d\n", p->jerseyNumber);
    printf("Nationality   : %s\n", p->nationality);
    printf("Monthly Salary: $%.2f\n", p->monthlySalary);
    printf("Team Name     : %s\n", p->teamName);
    printf("-----------------------------------------\n");
}

/* Prints formatted table column headers */
void printPlayerTableHeader(void) {
    printf("\n+------+----------------------+-----+--------+------------+--------+---------------+------------+------------------+\n");
    printf("| %-4s | %-20s | %-3s | %-6s | %-10s | %-6s | %-13s | %-10s | %-16s |\n",
           "ID", "Full Name", "Age", "Gender", "Position", "Jersey", "Nationality", "Salary($)", "Team");
    printf("+------+----------------------+-----+--------+------------+--------+---------------+------------+------------------+\n");
}

/* Prints one player record as a formatted table row */
void printPlayerTableRow(const Player *p) {
    char fullName[105];
    snprintf(fullName, sizeof(fullName), "%s %s", p->firstName, p->lastName);
    printf("| %-4d | %-20.20s | %-3d | %-6.6s | %-10.10s | #%-5d | %-13.13s | %-10.2f | %-16.16s |\n",
           p->playerID, fullName, p->age, p->gender, p->position,
           p->jerseyNumber, p->nationality, p->monthlySalary, p->teamName);
}

/* Finds the array index of a player by ID, or returns -1 if not found */
int findPlayerIndexByID(int id) {
    int i;
    for (i = 0; i < playerCount; i++) {
        if (playerArray[i].playerID == id) {
            return i;
        }
    }
    return -1;
}

/* ============================================================================
 * 7. QUESTION 1: ARRAY FUNCTIONS
 * ============================================================================ */

/* Registers a new player into the array while rejecting full array & duplicate IDs */
void addPlayer(void) {
    Player newPlayer;
    int id;

    if (playerCount >= MAX_PLAYERS) {
        printf("\nError: Player array is full (maximum %d players)! Cannot register more.\n", MAX_PLAYERS);
        return;
    }

    printf("\n--- Register New Player ---\n");
    id = readInt("Enter Unique Player ID (positive integer): ");
    if (id <= 0) {
        printf("Invalid Player ID! ID must be greater than 0.\n");
        return;
    }
    if (findPlayerIndexByID(id) != -1) {
        printf("Error: Player ID %d already exists! Duplicate IDs are not allowed.\n", id);
        return;
    }

    newPlayer.playerID = id;
    readPlayerDetails(&newPlayer);

    playerArray[playerCount] = newPlayer;
    playerCount++;

    printf("\nPlayer registered successfully! Total players: %d\n", playerCount);
}

/* Displays all registered players in a formatted table */
void displayPlayers(void) {
    int i;
    if (playerCount == 0) {
        printf("\nNo players are currently registered in the array.\n");
        return;
    }

    printPlayerTableHeader();
    for (i = 0; i < playerCount; i++) {
        printPlayerTableRow(&playerArray[i]);
    }
    printf("+------+----------------------+-----+--------+------------+--------+---------------+------------+------------------+\n");
    printf("Total registered players: %d\n", playerCount);
}

/* Searches for a player in the array using Player ID */
void searchPlayerByID(void) {
    int id, index;

    if (playerCount == 0) {
        printf("\nPlayer list is empty. Nothing to search.\n");
        return;
    }

    id = readInt("\nEnter Player ID to search: ");
    index = findPlayerIndexByID(id);

    if (index == -1) {
        printf("\nPlayer with ID %d was not found.\n", id);
    } else {
        printf("\nPlayer found at array index %d (Record #%d):\n", index, index + 1);
        printPlayerDetails(&playerArray[index]);
    }
}

/* Updates an existing player's information and saves previous state to Stack */
void updatePlayer(void) {
    int id, index, fieldChoice;
    Player previousState;

    if (playerCount == 0) {
        printf("\nPlayer list is empty. Nothing to update.\n");
        return;
    }

    id = readInt("\nEnter Player ID to update: ");
    index = findPlayerIndexByID(id);

    if (index == -1) {
        printf("\nPlayer with ID %d was not found.\n", id);
        return;
    }

    printf("\nCurrent Player Details:\n");
    printPlayerDetails(&playerArray[index]);

    printf("What would you like to update?\n");
    printf("  1. First Name\n");
    printf("  2. Last Name\n");
    printf("  3. Age\n");
    printf("  4. Gender\n");
    printf("  5. Position\n");
    printf("  6. Jersey Number\n");
    printf("  7. Nationality\n");
    printf("  8. Monthly Salary\n");
    printf("  9. Team Name\n");
    printf(" 10. Update All Details\n");
    printf("  0. Cancel Update\n");
    fieldChoice = readInt("Enter your choice: ");

    if (fieldChoice == 0) {
        printf("Update cancelled.\n");
        return;
    }
    if (fieldChoice < 1 || fieldChoice > 10) {
        printf("Invalid choice! Update cancelled.\n");
        return;
    }

    /* Save a copy of the player's previous state onto the Stack before modifying */
    previousState = playerArray[index];
    pushHistory(previousState, "UPDATE");

    switch (fieldChoice) {
        case 1:
            readNonEmptyString("Enter New First Name: ",
                               playerArray[index].firstName,
                               sizeof(playerArray[index].firstName));
            break;
        case 2:
            readNonEmptyString("Enter New Last Name: ",
                               playerArray[index].lastName,
                               sizeof(playerArray[index].lastName));
            break;
        case 3:
            playerArray[index].age = readValidAge();
            break;
        case 4:
            selectGender(playerArray[index].gender);
            break;
        case 5:
            selectPosition(playerArray[index].position);
            break;
        case 6:
            playerArray[index].jerseyNumber = readValidJerseyNumber();
            break;
        case 7:
            readNonEmptyString("Enter New Nationality: ",
                               playerArray[index].nationality,
                               sizeof(playerArray[index].nationality));
            break;
        case 8:
            playerArray[index].monthlySalary = readValidSalary();
            break;
        case 9:
            readNonEmptyString("Enter New Team Name: ",
                               playerArray[index].teamName,
                               sizeof(playerArray[index].teamName));
            break;
        case 10:
            readPlayerDetails(&playerArray[index]);
            break;
    }

    printf("\nPlayer ID %d updated successfully! (Previous record saved to history stack)\n", id);
}

/* Deletes a player by ID, saves previous state to Stack, and shifts elements left */
void deletePlayer(void) {
    int id, index, i;

    if (playerCount == 0) {
        printf("\nPlayer list is empty. Nothing to delete.\n");
        return;
    }

    id = readInt("\nEnter Player ID to delete: ");
    index = findPlayerIndexByID(id);

    if (index == -1) {
        printf("\nPlayer with ID %d was not found.\n", id);
        return;
    }

    /* Push deleted player record onto Stack before removing it */
    pushHistory(playerArray[index], "DELETE");

    /* Shift remaining elements one position to the left so no gaps remain */
    for (i = index; i < playerCount - 1; i++) {
        playerArray[i] = playerArray[i + 1];
    }
    playerCount--;

    printf("\nPlayer ID %d deleted successfully! Remaining players shifted.\n", id);
}

/* ============================================================================
 * 8. QUESTION 2: SINGLY LINKED LIST FUNCTIONS
 * ============================================================================ */

/* Checks whether a Player ID already exists inside the linked list */
int isDuplicateLinkedListID(int id) {
    PlayerNode *current = head; /* Start traversal from the head node */
    while (current != NULL) {
        if (current->data.playerID == id) {
            return 1;
        }
        current = current->next; /* Move pointer to the next node */
    }
    return 0;
}

/* Dynamically allocates a node and inserts it at the beginning of the linked list */
void insertPlayerAtBeginning(void) {
    PlayerNode *newNode;
    int id;

    id = readInt("\nEnter Unique Active Player ID (positive integer): ");
    if (id <= 0) {
        printf("Invalid Player ID! ID must be greater than 0.\n");
        return;
    }
    if (isDuplicateLinkedListID(id)) {
        printf("Error: Player ID %d already exists in the active linked list!\n", id);
        return;
    }

    /* Allocate memory on the heap for one PlayerNode */
    newNode = (PlayerNode *)malloc(sizeof(PlayerNode));
    if (newNode == NULL) {
        printf("Memory allocation failed! Cannot insert player.\n");
        return;
    }

    newNode->data.playerID = id;
    readPlayerDetails(&(newNode->data));

    /* Point the new node's 'next' to the current head, then update head */
    newNode->next = head;
    head = newNode;

    printf("\nActive player inserted at the beginning of the linked list successfully!\n");
}

/* Dynamically allocates a node and inserts it at the end of the linked list */
void insertPlayerAtEnd(void) {
    PlayerNode *newNode;
    PlayerNode *current;
    int id;

    id = readInt("\nEnter Unique Active Player ID (positive integer): ");
    if (id <= 0) {
        printf("Invalid Player ID! ID must be greater than 0.\n");
        return;
    }
    if (isDuplicateLinkedListID(id)) {
        printf("Error: Player ID %d already exists in the active linked list!\n", id);
        return;
    }

    newNode = (PlayerNode *)malloc(sizeof(PlayerNode));
    if (newNode == NULL) {
        printf("Memory allocation failed! Cannot insert player.\n");
        return;
    }

    newNode->data.playerID = id;
    readPlayerDetails(&(newNode->data));
    newNode->next = NULL; /* Since it goes at the end, its next pointer is NULL */

    if (head == NULL) {
        head = newNode;
    } else {
        current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }

    printf("\nActive player inserted at the end of the linked list successfully!\n");
}

/* Searches for an active player in the linked list by Player ID */
void searchLinkedListPlayer(void) {
    PlayerNode *current = head;
    int id, position = 1;

    if (head == NULL) {
        printf("\nThe active player linked list is empty.\n");
        return;
    }

    id = readInt("\nEnter Active Player ID to search: ");
    while (current != NULL) {
        if (current->data.playerID == id) {
            printf("\nActive player found at node position %d:\n", position);
            printPlayerDetails(&(current->data));
            return;
        }
        current = current->next;
        position++;
    }

    printf("\nActive player with ID %d was not found in the linked list.\n", id);
}

/* Updates an existing active player inside the singly linked list */
void updateLinkedListPlayer(void) {
    PlayerNode *current = head;
    int id;

    if (head == NULL) {
        printf("\nThe active player linked list is empty.\n");
        return;
    }

    id = readInt("\nEnter Active Player ID to update: ");
    while (current != NULL) {
        if (current->data.playerID == id) {
            printf("\nCurrent Active Player Details:\n");
            printPlayerDetails(&(current->data));
            printf("Enter updated details for Player ID %d:\n", id);
            readPlayerDetails(&(current->data));
            printf("\nActive player ID %d updated successfully!\n", id);
            return;
        }
        current = current->next;
    }

    printf("\nActive player with ID %d was not found in the linked list.\n", id);
}

/* Deletes an active player by ID (handles head node, middle/tail nodes, and not found) */
void deleteLinkedListPlayer(void) {
    PlayerNode *current = head;
    PlayerNode *previous = NULL;
    int id;

    if (head == NULL) {
        printf("\nThe active player linked list is empty. Nothing to delete.\n");
        return;
    }

    id = readInt("\nEnter Active Player ID to delete: ");

    /* Case 1: Node to delete is the head node */
    if (head->data.playerID == id) {
        head = head->next; /* Advance head pointer to the second node */
        free(current);     /* Free memory of the old head node */
        printf("\nActive player ID %d (head node) deleted successfully!\n", id);
        return;
    }

    /* Case 2: Search for the node in the rest of the list */
    while (current != NULL && current->data.playerID != id) {
        previous = current;
        current = current->next;
    }

    /* Case 3: Player ID was not found */
    if (current == NULL) {
        printf("\nActive player with ID %d was not found in the linked list.\n", id);
        return;
    }

    /* Bypass the deleted node and release its memory */
    previous->next = current->next;
    free(current);
    printf("\nActive player ID %d deleted successfully from the linked list!\n", id);
}

/* Traverses and displays all nodes in the singly linked list */
void displayLinkedList(void) {
    PlayerNode *current = head;
    int totalNodes = 0;

    if (head == NULL) {
        printf("\nThe active player linked list is empty.\n");
        return;
    }

    printPlayerTableHeader();
    while (current != NULL) {
        printPlayerTableRow(&(current->data));
        current = current->next;
        totalNodes++;
    }
    printf("+------+----------------------+-----+--------+------------+--------+---------------+------------+------------------+\n");
    printf("Total active players (nodes) in linked list: %d\n", totalNodes);
}

/* Counts and returns the total number of nodes in the linked list */
int countLinkedListPlayers(void) {
    PlayerNode *current = head;
    int count = 0;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

/* Releases all dynamically allocated nodes in the linked list before exiting */
void freeLinkedList(void) {
    PlayerNode *current = head;
    PlayerNode *nextNode;
    while (current != NULL) {
        nextNode = current->next; /* Save pointer to next node before freeing */
        free(current);
        current = nextNode;
    }
    head = NULL;
}

/* ============================================================================
 * 9. QUESTION 3: QUEUE FUNCTIONS (FIFO)
 * ============================================================================ */

/* Returns 1 if the registration queue is empty, 0 otherwise */
int isQueueEmpty(void) {
    return (registrationQueue.count == 0);
}

/* Returns 1 if the registration queue is full, 0 otherwise */
int isQueueFull(void) {
    return (registrationQueue.count == MAX_QUEUE);
}

/* Adds a new player registration request to the rear of the queue */
void enqueueRequest(void) {
    RegistrationRequest req;

    if (isQueueFull()) {
        printf("\nQueue Overflow! Registration queue is full (max %d requests).\n", MAX_QUEUE);
        return;
    }

    printf("\n--- Submit Player Registration Request ---\n");
    req.requestID = nextRequestID++;
    readNonEmptyString("Enter Applicant First Name: ", req.firstName, sizeof(req.firstName));
    readNonEmptyString("Enter Applicant Last Name: ", req.lastName, sizeof(req.lastName));
    req.age = readValidAge();
    selectGender(req.gender);
    selectPosition(req.position);
    req.jerseyNumber = readValidJerseyNumber();
    readNonEmptyString("Enter Nationality: ", req.nationality, sizeof(req.nationality));
    req.expectedSalary = readValidSalary();
    readNonEmptyString("Enter Desired Team Name: ", req.teamName, sizeof(req.teamName));

    /* Circular increment of rear index */
    registrationQueue.rear = (registrationQueue.rear + 1) % MAX_QUEUE;
    registrationQueue.requests[registrationQueue.rear] = req;
    registrationQueue.count++;

    printf("\nRequest #%d for %s %s added to the rear of the queue.\n",
           req.requestID, req.firstName, req.lastName);
}

/* Processes and removes the oldest pending request from the front of the queue */
void dequeueRequest(void) {
    RegistrationRequest processed;

    if (isQueueEmpty()) {
        printf("\nQueue is empty! There are no pending registration requests to process.\n");
        return;
    }

    processed = registrationQueue.requests[registrationQueue.front];
    registrationQueue.front = (registrationQueue.front + 1) % MAX_QUEUE;
    registrationQueue.count--;

    printf("\n--- Processing Oldest Registration Request (FIFO) ---\n");
    printf("Request ID      : #%d\n", processed.requestID);
    printf("Applicant Name  : %s %s\n", processed.firstName, processed.lastName);
    printf("Age / Gender    : %d / %s\n", processed.age, processed.gender);
    printf("Position        : %s (Jersey #%d)\n", processed.position, processed.jerseyNumber);
    printf("Nationality     : %s\n", processed.nationality);
    printf("Expected Salary : $%.2f\n", processed.expectedSalary);
    printf("Desired Team    : %s\n", processed.teamName);
    printf("Status          : PROCESSED AND REMOVED FROM FRONT OF QUEUE.\n");
    printf("Remaining pending requests: %d\n", registrationQueue.count);
}

/* Displays all pending requests in exact FIFO processing order */
void displayPendingRequests(void) {
    int i, index;

    if (isQueueEmpty()) {
        printf("\nQueue is empty! No pending registration requests.\n");
        return;
    }

    printf("\n--- Pending Registration Requests (Front -> Rear) ---\n");
    printf("+-------+--------+----------------------+-----+------------+--------+------------+------------------+\n");
    printf("| %-5s | %-6s | %-20s | %-3s | %-10s | %-6s | %-10s | %-16s |\n",
           "Order", "Req ID", "Applicant Name", "Age", "Position", "Jersey", "Salary($)", "Desired Team");
    printf("+-------+--------+----------------------+-----+------------+--------+------------+------------------+\n");

    for (i = 0; i < registrationQueue.count; i++) {
        char fullName[105];
        index = (registrationQueue.front + i) % MAX_QUEUE;
        snprintf(fullName, sizeof(fullName), "%s %s",
                 registrationQueue.requests[index].firstName,
                 registrationQueue.requests[index].lastName);
        printf("| %-5d | #%-5d | %-20.20s | %-3d | %-10.10s | #%-5d | %-10.2f | %-16.16s |\n",
               i + 1,
               registrationQueue.requests[index].requestID,
               fullName,
               registrationQueue.requests[index].age,
               registrationQueue.requests[index].position,
               registrationQueue.requests[index].jerseyNumber,
               registrationQueue.requests[index].expectedSalary,
               registrationQueue.requests[index].teamName);
    }
    printf("+-------+--------+----------------------+-----+------------+--------+------------+------------------+\n");
    printf("Total pending requests: %d\n", registrationQueue.count);
}

/* Helper to demonstrate FIFO principle clearly using 3 sample requests (John, Peter, David) */
void demonstrateQueueFIFO(void) {
    RegistrationRequest samples[3] = {
        { 0, "John",  "Mugisha", 21, "Male", "Forward",    9,  "Rwanda", 1500.0, "Kigali FC" },
        { 0, "Peter", "Niyonzima", 23, "Male", "Midfielder", 8, "Rwanda", 1400.0, "Kigali FC" },
        { 0, "David", "Habimana", 20, "Male", "Defender",   4,  "Rwanda", 1300.0, "Kigali FC" }
    };
    int i;

    if (registrationQueue.count + 3 > MAX_QUEUE) {
        printf("\nNot enough space in queue to enqueue 3 demo requests.\n");
        return;
    }

    printf("\n=== DEMONSTRATING FIFO QUEUE WITH 3 REQUESTS ===\n");
    for (i = 0; i < 3; i++) {
        samples[i].requestID = nextRequestID++;
        registrationQueue.rear = (registrationQueue.rear + 1) % MAX_QUEUE;
        registrationQueue.requests[registrationQueue.rear] = samples[i];
        registrationQueue.count++;
        printf("Enqueued Request #%d: %s %s (%s)\n",
               samples[i].requestID, samples[i].firstName, samples[i].lastName, samples[i].position);
    }

    displayPendingRequests();

    printf("\nProcessing all 3 demo requests in FIFO order...\n");
    for (i = 0; i < 3; i++) {
        dequeueRequest();
    }
}

/* ============================================================================
 * 10. QUESTION 4: SEARCHING AND SORTING FUNCTIONS
 * ============================================================================ */

/* A. Linear Search: checks records sequentially by Player ID */
void linearSearchPlayer(void) {
    int id, i;

    if (playerCount == 0) {
        printf("\nPlayer array is empty. Nothing to search.\n");
        return;
    }

    id = readInt("\n[Linear Search] Enter Player ID to search: ");
    for (i = 0; i < playerCount; i++) {
        if (playerArray[i].playerID == id) {
            printf("\nLinear Search Result: Player found at index %d (Record #%d)!\n", i, i + 1);
            printPlayerDetails(&playerArray[i]);
            return;
        }
    }

    printf("\nLinear Search Result: Player with ID %d does not exist.\n", id);
}

/* Helper: sorts playerArray by Player ID in ascending order before Binary Search */
void sortPlayersByIDAscending(void) {
    int i, j;
    Player temp;
    for (i = 0; i < playerCount - 1; i++) {
        for (j = 0; j < playerCount - 1 - i; j++) {
            if (playerArray[j].playerID > playerArray[j + 1].playerID) {
                temp = playerArray[j];
                playerArray[j] = playerArray[j + 1];
                playerArray[j + 1] = temp;
            }
        }
    }
}

/* B. Binary Search: sorts by Player ID ascending, then searches using divide & conquer */
void binarySearchPlayer(void) {
    int id, low, high, mid;

    if (playerCount == 0) {
        printf("\nPlayer array is empty. Nothing to search.\n");
        return;
    }

    id = readInt("\n[Binary Search] Enter Player ID to search: ");

    /* Binary Search requires the array to be sorted by the search key */
    sortPlayersByIDAscending();
    printf("Records sorted in ascending order by Player ID for Binary Search.\n");

    low = 0;
    high = playerCount - 1;

    while (low <= high) {
        mid = low + (high - low) / 2;
        if (playerArray[mid].playerID == id) {
            printf("\nBinary Search Result: Player found at sorted index %d (Record #%d)!\n",
                   mid, mid + 1);
            printPlayerDetails(&playerArray[mid]);
            return;
        } else if (playerArray[mid].playerID < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    printf("\nBinary Search Result: Player with ID %d does not exist.\n", id);
}

/* C. Bubble Sort: sorts complete Player records by Monthly Salary (Ascending or Descending) */
void bubbleSortPlayers(void) {
    int orderChoice, i, j, swapped;
    Player temp;

    if (playerCount == 0) {
        printf("\nPlayer array is empty. Nothing to sort.\n");
        return;
    }

    printf("\n--- Bubble Sort Players by Monthly Salary ---\n");
    printf("1. Ascending Order (Lowest Salary to Highest Salary)\n");
    printf("2. Descending Order (Highest Salary to Lowest Salary)\n");
    orderChoice = readInt("Choose sort order (1 or 2): ");

    if (orderChoice != 1 && orderChoice != 2) {
        printf("Invalid sort order choice! Returning to menu.\n");
        return;
    }

    printf("\n=== PLAYERS BEFORE BUBBLE SORT ===\n");
    displayPlayers();

    for (i = 0; i < playerCount - 1; i++) {
        swapped = 0;
        for (j = 0; j < playerCount - 1 - i; j++) {
            int shouldSwap = 0;
            if (orderChoice == 1 && playerArray[j].monthlySalary > playerArray[j + 1].monthlySalary) {
                shouldSwap = 1;
            } else if (orderChoice == 2 && playerArray[j].monthlySalary < playerArray[j + 1].monthlySalary) {
                shouldSwap = 1;
            }

            if (shouldSwap) {
                /* Swap the complete Player structures, not just salary */
                temp = playerArray[j];
                playerArray[j] = playerArray[j + 1];
                playerArray[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break; /* Array is already sorted */
        }
    }

    printf("\n=== PLAYERS AFTER BUBBLE SORT (%s) ===\n",
           (orderChoice == 1) ? "ASCENDING SALARY" : "DESCENDING SALARY");
    displayPlayers();
}

/* ============================================================================
 * 11. QUESTION 5: STACK FUNCTIONS (LIFO)
 * ============================================================================ */

/* Returns 1 if the history stack is empty, 0 otherwise */
int isStackEmpty(void) {
    return (historyStack.top == -1);
}

/* Returns 1 if the history stack is full, 0 otherwise */
int isStackFull(void) {
    return (historyStack.top == MAX_STACK - 1);
}

/* Pushes a player's previous state and operation type onto the stack */
void pushHistory(Player previousRecord, const char *operationType) {
    if (isStackFull()) {
        printf("\nWarning: Modification history stack overflow! Cannot save undo history.\n");
        return;
    }

    historyStack.top++;
    historyStack.entries[historyStack.top].previousRecord = previousRecord;
    strncpy(historyStack.entries[historyStack.top].operationType,
            operationType,
            sizeof(historyStack.entries[historyStack.top].operationType) - 1);
    historyStack.entries[historyStack.top].operationType[sizeof(historyStack.entries[historyStack.top].operationType) - 1] = '\0';
}

/* Pops the top history entry from the stack; returns 1 on success, 0 on underflow */
int popHistory(HistoryEntry *removedEntry) {
    if (isStackEmpty()) {
        return 0;
    }

    *removedEntry = historyStack.entries[historyStack.top];
    historyStack.top--;
    return 1;
}

/* Undoes the most recent UPDATE or DELETE by popping and restoring the record */
void undoLastModification(void) {
    HistoryEntry lastChange;
    int index;

    if (isStackEmpty()) {
        printf("\nNothing to undo.\n");
        return;
    }

    /* Check array capacity before popping if the last operation was DELETE */
    if (strcmp(historyStack.entries[historyStack.top].operationType, "DELETE") == 0 &&
        playerCount >= MAX_PLAYERS) {
        printf("\nCannot undo DELETE! Player array is currently full (%d players).\n", MAX_PLAYERS);
        return;
    }

    if (!popHistory(&lastChange)) {
        printf("\nNothing to undo.\n");
        return;
    }

    if (strcmp(lastChange.operationType, "UPDATE") == 0) {
        index = findPlayerIndexByID(lastChange.previousRecord.playerID);
        if (index != -1) {
            playerArray[index] = lastChange.previousRecord;
            printf("\nUndo successful! Restored Player ID %d (%s %s) to pre-UPDATE state.\n",
                   lastChange.previousRecord.playerID,
                   lastChange.previousRecord.firstName,
                   lastChange.previousRecord.lastName);
            printPlayerDetails(&playerArray[index]);
        } else {
            printf("\nCould not find Player ID %d in the array to restore UPDATE.\n",
                   lastChange.previousRecord.playerID);
        }
    } else if (strcmp(lastChange.operationType, "DELETE") == 0) {
        if (findPlayerIndexByID(lastChange.previousRecord.playerID) != -1) {
            printf("\nCannot restore deleted Player ID %d because that ID already exists.\n",
                   lastChange.previousRecord.playerID);
            return;
        }
        playerArray[playerCount] = lastChange.previousRecord;
        playerCount++;
        printf("\nUndo successful! Restored deleted Player ID %d (%s %s) back into the array.\n",
               lastChange.previousRecord.playerID,
               lastChange.previousRecord.firstName,
               lastChange.previousRecord.lastName);
        printPlayerDetails(&playerArray[playerCount - 1]);
    }
}

/* Displays all modification history entries from top of stack to bottom */
void displayModificationHistory(void) {
    int i;

    if (isStackEmpty()) {
        printf("\nNothing to undo. Modification history stack is empty.\n");
        return;
    }

    printf("\n--- Modification History Stack (Top -> Bottom) ---\n");
    printf("+-------+-----------+------+----------------------+------------+------------+\n");
    printf("| %-5s | %-9s | %-4s | %-20s | %-10s | %-10s |\n",
           "Stack", "Operation", "ID", "Previous Full Name", "Position", "Salary($)");
    printf("+-------+-----------+------+----------------------+------------+------------+\n");

    for (i = historyStack.top; i >= 0; i--) {
        char fullName[105];
        Player p = historyStack.entries[i].previousRecord;
        snprintf(fullName, sizeof(fullName), "%s %s", p.firstName, p.lastName);
        printf("| %-5s | %-9s | %-4d | %-20.20s | %-10.10s | %-10.2f |\n",
               (i == historyStack.top) ? "TOP" : "",
               historyStack.entries[i].operationType,
               p.playerID,
               fullName,
               p.position,
               p.monthlySalary);
    }
    printf("+-------+-----------+------+----------------------+------------+------------+\n");
    printf("Total entries in history stack: %d\n", historyStack.top + 1);
}

/* ============================================================================
 * 12. FILE HANDLING FUNCTIONS
 * ============================================================================ */

/* Saves all registered player records from playerArray into players.txt */
void savePlayersToFile(void) {
    FILE *file;
    int i;

    file = fopen(DATA_FILE, "w");
    if (file == NULL) {
        printf("\nError: Could not open '%s' for writing.\n", DATA_FILE);
        return;
    }

    for (i = 0; i < playerCount; i++) {
        fprintf(file, "%d|%s|%s|%d|%s|%s|%d|%s|%.2f|%s\n",
                playerArray[i].playerID,
                playerArray[i].firstName,
                playerArray[i].lastName,
                playerArray[i].age,
                playerArray[i].gender,
                playerArray[i].position,
                playerArray[i].jerseyNumber,
                playerArray[i].nationality,
                playerArray[i].monthlySalary,
                playerArray[i].teamName);
    }

    fclose(file);
    printf("\nSuccessfully saved %d player record(s) to '%s'.\n", playerCount, DATA_FILE);
}

/* Loads saved player records from players.txt while preventing duplicates */
void loadPlayersFromFile(void) {
    FILE *file;
    Player temp;
    int loadedCount = 0;
    int skippedDuplicates = 0;
    int fieldsRead;

    file = fopen(DATA_FILE, "r");
    if (file == NULL) {
        printf("No existing '%s' file found. Starting with an empty player list.\n", DATA_FILE);
        return;
    }

    while (1) {
        fieldsRead = fscanf(file,
                            "%d|%49[^|]|%49[^|]|%d|%14[^|]|%24[^|]|%d|%49[^|]|%lf|%49[^\r\n]\n",
                            &temp.playerID,
                            temp.firstName,
                            temp.lastName,
                            &temp.age,
                            temp.gender,
                            temp.position,
                            &temp.jerseyNumber,
                            temp.nationality,
                            &temp.monthlySalary,
                            temp.teamName);

        if (fieldsRead == EOF) {
            break;
        }
        if (fieldsRead != 10) {
            /* Skip any malformed line safely */
            int ch;
            while ((ch = fgetc(file)) != '\n' && ch != EOF) {}
            continue;
        }

        if (playerCount >= MAX_PLAYERS) {
            printf("Warning: Array capacity reached (%d). Remaining records in file not loaded.\n",
                   MAX_PLAYERS);
            break;
        }

        if (findPlayerIndexByID(temp.playerID) != -1) {
            skippedDuplicates++;
            continue;
        }

        /* Validate loaded numeric ranges before accepting record */
        if (temp.playerID <= 0 ||
            temp.age < MIN_AGE || temp.age > MAX_AGE ||
            temp.jerseyNumber < MIN_JERSEY || temp.jerseyNumber > MAX_JERSEY ||
            temp.monthlySalary < 0.0) {
            continue;
        }

        playerArray[playerCount] = temp;
        playerCount++;
        loadedCount++;
    }

    fclose(file);
    printf("Loaded %d player record(s) from '%s'.", loadedCount, DATA_FILE);
    if (skippedDuplicates > 0) {
        printf(" (Skipped %d duplicate ID(s).)", skippedDuplicates);
    }
    printf("\n");
}
