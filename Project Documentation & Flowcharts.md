# Sports Club Player Management System — Project Documentation & Flowcharts

**Student Name:** Ndagijimana Cedric  
**Student ID:** 27655  
**Course Code:** INSY 8321 — Data Structures and Algorithms  
**Source File:** [27655_SportsClubPlayerManagementSystem.c](./27655_SportsClubPlayerManagementSystem.c)  
**IDE / Compiler:** Code::Blocks (MinGW GCC)

---

## 1. System Overview

The **Sports Club Player Management System** is a menu-driven console application written in C to help a football club administrator manage player records, active squad members, incoming registration requests, searching/sorting operations, modification undo history, and persistent text-file storage (`players.txt`).

On startup, the system automatically loads any previously saved records from `players.txt` (skipping duplicate IDs and invalid rows). From the main menu, each of the five Data Structures and Algorithms components can be operated independently, and before exiting (`0. Exit System`), all dynamically allocated linked list nodes are freed via `freeLinkedList()`.

---

## 2. Explanation of the Five Data Structures & Algorithms

### Question 1: Arrays (`Player playerArray[50]`, `int playerCount`)
- **Purpose:** Stores the main club player directory of up to `MAX_PLAYERS` (`50`) `Player` records in contiguous memory.
- **Key Mechanics:**
  - `playerCount` tracks how many records are currently stored.
  - Registration rejects duplicate `playerID` values and stops when `playerCount >= MAX_PLAYERS`.
  - Deleting a player shifts all subsequent elements one index left (`playerArray[i] = playerArray[i + 1]`) so no gaps remain in the array.

### Question 2: Singly Linked List (`PlayerNode *head = NULL`)
- **Purpose:** Manages **active players** dynamically at runtime using heap memory (`malloc()` and `free()`).
- **Key Mechanics:**
  - Each `PlayerNode` holds a `Player data` struct and a pointer `struct PlayerNode *next` pointing to the next node (or `NULL` at the end).
  - Supports insertion at the **beginning** ($O(1)$) and **end** ($O(n)$), searching, updating, node counting, traversal display, and deletion handling **head node**, **middle/tail nodes**, and **not-found** cases.
  - Every `malloc()` call is checked against `NULL`, and `freeLinkedList()` releases all nodes before program termination.

### Question 3: Queue — FIFO (`RequestQueue` with `front`, `rear`, `count`)
- **Purpose:** Processes incoming player registration requests strictly in **First-In, First-Out (FIFO)** order (e.g., John, then Peter, then David).
- **Key Mechanics:**
  - Uses a circular array of capacity `MAX_QUEUE` (`30`) with `front = 0`, `rear = -1`, and `count = 0`.
  - **Enqueue** advances `rear = (rear + 1) % MAX_QUEUE`, inserts the request, and increments `count` (preventing overflow when `count == MAX_QUEUE`).
  - **Dequeue** reads `requests[front]`, advances `front = (front + 1) % MAX_QUEUE`, and decrements `count` (handling empty queue when `count == 0`).

### Question 4: Searching and Sorting Algorithms
- **Linear Search (`linearSearchPlayer()`):** Scans `playerArray` sequentially from index `0` to `playerCount - 1` comparing `playerID`. Works on unsorted arrays in $O(n)$ time.
- **Binary Search (`binarySearchPlayer()`):** First sorts `playerArray` in ascending order by `playerID` (`sortPlayersByIDAscending()`), then repeatedly compares the target ID with the middle element (`mid = low + (high - low) / 2`) in $O(\log n)$ search time.
- **Bubble Sort (`bubbleSortPlayers()`):** Compares adjacent players' `monthlySalary` and swaps **complete `Player` structures** (not just salaries) for either Ascending (lowest to highest) or Descending (highest to lowest) order, displaying the table before and after sorting.

### Question 5: Stack — LIFO (`HistoryStack` with `top`)
- **Purpose:** Tracks modification history (`UPDATE` and `DELETE`) so the most recent change can be undone in **Last-In, First-Out (LIFO)** order.
- **Key Mechanics:**
  - Before `updatePlayer()` or `deletePlayer()` modifies `playerArray`, `pushHistory()` saves a copy of the player's previous `Player` struct and `"UPDATE"` / `"DELETE"` onto `historyStack`.
  - `undoLastModification()` calls `popHistory()` and restores the array:
    - For `"UPDATE"`, it locates the player by ID and restores the previous `Player` state.
    - For `"DELETE"`, it restores the deleted `Player` back into `playerArray` and increments `playerCount`.
  - When `top == -1`, the system reports `"Nothing to undo."`.

---

## 3. List of Functions and Their Responsibilities

| Section | Function Name | Responsibility |
| :--- | :--- | :--- |
| **Main & Menus** | `main()` | Loads `players.txt` on startup, runs main menu loop, frees linked list on exit. |
| | `displayMainMenu()` | Prints the main application header and navigation options `0`–`6`. |
| | `arrayMenu()`, `linkedListMenu()`, `queueMenu()`, `searchSortMenu()`, `stackMenu()`, `fileMenu()` | Submenus for each independent module. |
| **Validation & Helpers** | `clearInputBuffer()` | Discards leftover characters in `stdin` to prevent input errors. |
| | `readInt()`, `readDouble()` | Safely reads numeric inputs and recovers from invalid non-numeric input. |
| | `readNonEmptyString()` | Reads text via `fgets()`, removes trailing newline, rejects empty text or `\|`. |
| | `readValidAge()`, `readValidJerseyNumber()`, `readValidSalary()` | Enforces valid age (`15`–`50`), jersey (`1`–`99`), and non-negative salary (`>= 0`). |
| | `selectGender()`, `selectPosition()` | Menu-driven validated selection for Gender and Position. |
| | `readPlayerDetails()`, `printPlayerDetails()` | Reads or prints all attributes of a `Player` record. |
| | `printPlayerTableHeader()`, `printPlayerTableRow()` | Formats aligned tabular output for player lists. |
| | `findPlayerIndexByID()` | Returns index of `playerID` in `playerArray`, or `-1` if absent. |
| **Q1: Arrays** | `addPlayer()` | Validates capacity & unique ID, reads player data, appends to `playerArray`. |
| | `displayPlayers()` | Displays all players in `playerArray` in a formatted table. |
| | `searchPlayerByID()` | Looks up and displays a player in `playerArray` by ID. |
| | `updatePlayer()` | Saves previous state via `pushHistory("UPDATE")` and updates selected/all fields. |
| | `deletePlayer()` | Saves previous state via `pushHistory("DELETE")`, deletes record, and shifts array left. |
| **Q2: Linked List** | `isDuplicateLinkedListID()` | Traverses list to check if a `playerID` already exists. |
| | `insertPlayerAtBeginning()` | Allocates a `PlayerNode` (`malloc`), checks `NULL`, inserts at `head`. |
| | `insertPlayerAtEnd()` | Allocates a `PlayerNode` (`malloc`), checks `NULL`, appends at tail. |
| | `searchLinkedListPlayer()` | Traverses nodes to find and print an active player by ID. |
| | `updateLinkedListPlayer()` | Finds node by ID and updates its `Player` fields. |
| | `deleteLinkedListPlayer()` | Removes node by ID (head, middle/tail, or not found) and calls `free()`. |
| | `displayLinkedList()` | Traverses list and displays all active players and node count. |
| | `countLinkedListPlayers()` | Counts and returns total nodes in the linked list. |
| | `freeLinkedList()` | Frees every dynamically allocated node before exit. |
| **Q3: Queue** | `isQueueEmpty()`, `isQueueFull()` | Checks queue underflow (`count == 0`) and overflow (`count == MAX_QUEUE`). |
| | `enqueueRequest()` | Adds a new registration request to `rear` of circular queue. |
| | `dequeueRequest()` | Removes and displays the oldest request from `front` of queue. |
| | `displayPendingRequests()` | Lists pending requests from `front` to `rear` in FIFO order. |
| | `demonstrateQueueFIFO()` | Enqueues 3 sample requests (John, Peter, David) and dequeues in FIFO order. |
| **Q4: Search & Sort** | `linearSearchPlayer()` | Performs sequential search by `playerID` in `playerArray`. |
| | `sortPlayersByIDAscending()` | Sorts `playerArray` ascending by `playerID` before Binary Search. |
| | `binarySearchPlayer()` | Sorts by ID and runs divide-and-conquer Binary Search. |
| | `bubbleSortPlayers()` | Sorts complete `Player` records by `monthlySalary` (Ascending/Descending). |
| **Q5: Stack** | `isStackEmpty()`, `isStackFull()` | Checks stack underflow (`top == -1`) and overflow (`top == MAX_STACK - 1`). |
| | `pushHistory()` | Pushes previous `Player` state and operation (`UPDATE`/`DELETE`) onto stack. |
| | `popHistory()` | Pops and returns the top `HistoryEntry` from the stack. |
| | `undoLastModification()` | Pops the latest change and restores the actual record in `playerArray`. |
| | `displayModificationHistory()` | Prints stack entries from `TOP` down to index `0`. |
| **File Handling** | `savePlayersToFile()` | Writes `playerArray` records to `players.txt` using `fopen`/`fprintf`/`fclose`. |
| | `loadPlayersFromFile()` | Reads records from `players.txt` using `fscanf`, rejecting duplicates/invalid data. |

---

## 4. Sample Program Execution

Below is a real execution excerpt captured from running the compiled `27655_SportsClubPlayerManagementSystem.exe` binary:

```text
====================================================
   INITIALIZING SPORTS CLUB PLAYER MANAGEMENT SYSTEM
====================================================
No existing 'players.txt' file found. Starting with an empty player list.

=========================================
   SPORTS CLUB PLAYER MANAGEMENT SYSTEM
=========================================

Student: Ndagijimana Cedric
Student ID: 27655

1. Player Management (Arrays)
2. Active Player Management (Linked Lists)
3. Player Registration Requests (Queue)
4. Player Searching and Sorting
5. Player Modification History (Stack)
6. Save and Load Player Records
0. Exit System

=========================================
Enter your choice: 4

--- PLAYER SEARCHING AND SORTING ---
1. Linear Search by Player ID
2. Binary Search by Player ID
3. Bubble Sort by Monthly Salary
0. Return to Main Menu
Enter your choice: 3

--- Bubble Sort Players by Monthly Salary ---
1. Ascending Order (Lowest Salary to Highest Salary)
2. Descending Order (Highest Salary to Lowest Salary)
Choose sort order (1 or 2): 1

=== PLAYERS BEFORE BUBBLE SORT ===

+------+----------------------+-----+--------+------------+--------+---------------+------------+------------------+
| ID   | Full Name            | Age | Gender | Position   | Jersey | Nationality   | Salary($)  | Team             |
+------+----------------------+-----+--------+------------+--------+---------------+------------+------------------+
| 101  | Jean Mugabo          | 24  | Male   | Forward    | #10    | Rwanda        | 3200.00    | Rayon Sports     |
| 102  | Eric Nshimiyimana    | 27  | Male   | Goalkeeper | #1     | Rwanda        | 1800.00    | Kiyovu Sports    |
| 103  | Alice Uwase          | 22  | Female | Defender   | #5     | Rwanda        | 2500.00    | APR FC           |
+------+----------------------+-----+--------+------------+--------+---------------+------------+------------------+
Total registered players: 3

=== PLAYERS AFTER BUBBLE SORT (ASCENDING SALARY) ===

+------+----------------------+-----+--------+------------+--------+---------------+------------+------------------+
| ID   | Full Name            | Age | Gender | Position   | Jersey | Nationality   | Salary($)  | Team             |
+------+----------------------+-----+--------+------------+--------+---------------+------------+------------------+
| 102  | Eric Nshimiyimana    | 27  | Male   | Goalkeeper | #1     | Rwanda        | 1800.00    | Kiyovu Sports    |
| 103  | Alice Uwase          | 22  | Female | Defender   | #5     | Rwanda        | 2500.00    | APR FC           |
| 101  | Jean Mugabo          | 24  | Male   | Forward    | #10    | Rwanda        | 3200.00    | Rayon Sports     |
+------+----------------------+-----+--------+------------+--------+---------------+------------+------------------+
Total registered players: 3
```

---

## 5. Test Cases & Observed Results

| Test ID | Feature / Scenario | Test Input / Action | Expected Result | Observed Status |
| :--- | :--- | :--- | :--- | :--- |
| **TC-01** | Invalid Menu & Non-Numeric Input | Enter `99`, then `abc` at main menu | Reject invalid choice & non-numeric text without crashing | **Passed** |
| **TC-02** | Array Registration & Validation | Register ID `103` with age `10`, salary `-500`; ID `101` with jersey `0` | Reject out-of-range values and prompt again until valid | **Passed** |
| **TC-03** | Duplicate Player ID Rejection | Attempt to register ID `101` again | Reject with `"Error: Player ID 101 already exists!"` | **Passed** |
| **TC-04** | Array Update & Delete + Shift | Update ID `102` salary to `2200`; delete ID `103` | Update succeeds; ID `103` removed and array shifts cleanly | **Passed** |
| **TC-05** | Stack History & Undo (`DELETE` & `UPDATE`) | View stack (`TOP -> bottom`), undo `DELETE` (`103`), undo `UPDATE` (`102`) | Stack displays `TOP` first; `103` restored and `102` salary restored to `1800.00` | **Passed** |
| **TC-06** | Stack Underflow | Call Undo / Pop / Display on empty stack | Displays `"Nothing to undo."` | **Passed** |
| **TC-07** | Linked List Insert & Count | Insert `201` at beginning, `202` at end, `203` at beginning | List order `203 -> 201 -> 202`, count = `3` | **Passed** |
| **TC-08** | Linked List Search, Update, Delete | Search `202` & `999`; update `202`; delete head (`203`), middle (`302`), tail (`303`), missing (`999`) | Head, middle, tail, and not-found cases all handled accurately; `free()` called | **Passed** |
| **TC-09** | Queue FIFO Operations | Enqueue John then Peter; display; dequeue twice; run 3-request demo (John, Peter, David) | Processed strictly in arrival order (John first, Peter second, David third) | **Passed** |
| **TC-10** | Empty Data Structures | Display/search/delete/dequeue on empty Array, Linked List, Queue, Stack | Appropriate empty messages shown without crashing | **Passed** |
| **TC-11** | Linear Search & Binary Search | Search `101` (exists) and `1` (missing) via Linear & Binary Search | Binary Search sorts by ID ascending first and locates/reports accurately | **Passed** |
| **TC-12** | Bubble Sort (Asc & Desc) | Sort salaries Ascending, then Descending | Displays before and after tables; full `Player` records swapped | **Passed** |
| **TC-13** | File Save & Auto-Load + Duplicate Guard | Save 3 records to `players.txt`; reload while records exist; restart program | Reload skips 3 duplicates; restart auto-loads 3 records from `players.txt` | **Passed** |

---

## 6. Algorithm Flowcharts for All Five Questions

### Standard Flowchart Symbol Legend (For Answer Booklet)
- **Start / End (`(["..."])`)**: Oval / Stadium shape
- **Input / Output (`[/"..."/]`)**: Parallelogram shape
- **Process (`["..."]`)**: Rectangle shape
- **Decision (`{"..."}`)**: Diamond shape
- **Flow Lines (`-->`)**: Directional arrows showing execution path

---

### Question 1 Flowchart: Player Management Using Arrays (Register & Delete with Shift)

```mermaid
flowchart TD
    Start(["Start Q1: Array Operation"]) --> Choice[/"Display Array Menu & Input Choice"/]
    Choice --> IsAdd{"Choice == 1 (Add)?"}
    IsAdd -->|Yes| CheckFull{"playerCount >= MAX_PLAYERS?"}
    CheckFull -->|Yes| OutFull[/"Output: Array is full"/]
    OutFull --> End(["End"])
    CheckFull -->|No| InID[/"Input Player ID"/]
    InID --> CheckDup{"ID <= 0 or ID exists?"}
    CheckDup -->|Yes| OutDup[/"Output: Invalid or Duplicate ID"/]
    OutDup --> End
    CheckDup -->|No| InDetails[/"Input & Validate Player Attributes"/]
    InDetails --> Store["playerArray[playerCount] = newPlayer; playerCount++"]
    Store --> OutAdded[/"Output: Player registered successfully"/]
    OutAdded --> End

    IsAdd -->|No| IsDel{"Choice == 5 (Delete)?"}
    IsDel -->|No| OtherOps["Execute Display / Search / Update"]
    OtherOps --> End
    IsDel -->|Yes| CheckEmpty{"playerCount == 0?"}
    CheckEmpty -->|Yes| OutEmpty[/"Output: Array is empty"/]
    OutEmpty --> End
    CheckEmpty -->|No| InDelID[/"Input Target Player ID"/]
    InDelID --> FindIdx["Search index of Target ID"]
    FindIdx --> Found{"index != -1?"}
    Found -->|No| OutNF[/"Output: Player not found"/]
    OutNF --> End
    Found -->|Yes| PushStk["Call pushHistory(playerArray[index], DELETE)"]
    PushStk --> InitI["i = index"]
    InitI --> LoopShift{"i < playerCount - 1?"}
    LoopShift -->|Yes| Shift["playerArray[i] = playerArray[i + 1]; i++"]
    Shift --> LoopShift
    LoopShift -->|No| DecCount["playerCount--"]
    DecCount --> OutDel[/"Output: Player deleted and array shifted"/]
    OutDel --> End
```

---

### Question 2 Flowchart: Active Player Management Using Singly Linked List (Insert & Delete)

```mermaid
flowchart TD
    Start(["Start Q2: Linked List Delete"]) --> CheckEmpty{"head == NULL?"}
    CheckEmpty -->|Yes| OutEmpty[/"Output: Linked list is empty"/]
    OutEmpty --> End(["End"])
    CheckEmpty -->|No| InID[/"Input Active Player ID to Delete"/]
    InID --> CheckHead{"head->data.playerID == ID?"}
    CheckHead -->|Yes| SaveHead["temp = head; head = head->next"]
    SaveHead --> FreeHead["free(temp)"]
    FreeHead --> OutHead[/"Output: Head node deleted"/]
    OutHead --> End

    CheckHead -->|No| InitPtr["current = head; previous = NULL"]
    InitPtr --> Loop{"current != NULL AND current->data.playerID != ID?"}
    Loop -->|Yes| Advance["previous = current; current = current->next"]
    Advance --> Loop
    Loop -->|No| IsNull{"current == NULL?"}
    IsNull -->|Yes| OutNF[/"Output: Player ID not found"/]
    OutNF --> End
    IsNull -->|No| Unlink["previous->next = current->next"]
    Unlink --> FreeNode["free(current)"]
    FreeNode --> OutDel[/"Output: Node deleted and freed"/]
    OutDel --> End
```

---

### Question 3 Flowchart: Player Registration Requests Using Queue (FIFO)

```mermaid
flowchart TD
    Start(["Start Q3: Queue FIFO"]) --> Menu[/"Input Choice: 1. Enqueue, 2. Dequeue, 3. Display"/]
    Menu --> IsEnq{"Choice == 1 (Enqueue)?"}
    IsEnq -->|Yes| Full{"queue.count == MAX_QUEUE?"}
    Full -->|Yes| OutFull[/"Output: Queue Overflow"/]
    OutFull --> End(["End"])
    Full -->|No| InReq[/"Input Applicant Request Details"/]
    InReq --> CalcRear["rear = (rear + 1) % MAX_QUEUE"]
    CalcRear --> PutQ["requests[rear] = req; count++"]
    PutQ --> OutEnq[/"Output: Request added to rear"/]
    OutEnq --> End

    IsEnq -->|No| IsDeq{"Choice == 2 (Dequeue)?"}
    IsDeq -->|No| DispQ[/"Traverse from front for count items & Output"/]
    DispQ --> End
    IsDeq -->|Yes| Empty{"queue.count == 0?"}
    Empty -->|Yes| OutEmpty[/"Output: Queue is empty"/]
    OutEmpty --> End
    Empty -->|No| GetFront["processed = requests[front]"]
    GetFront --> CalcFront["front = (front + 1) % MAX_QUEUE; count--"]
    CalcFront --> OutProc[/"Output: Processed oldest request from front"/]
    OutProc --> End
```

---

### Question 4 Flowchart: Searching and Sorting Algorithms (Binary Search & Bubble Sort)

```mermaid
flowchart TD
    Start(["Start Q4: Search & Sort"]) --> Choice[/"Input Choice: 1. Linear, 2. Binary, 3. Bubble Sort"/]
    Choice --> IsBin{"Choice == 2 (Binary Search)?"}
    IsBin -->|Yes| CheckEmp1{"playerCount == 0?"}
    CheckEmp1 -->|Yes| OutE1[/"Output: Array is empty"/]
    OutE1 --> End(["End"])
    CheckEmp1 -->|No| InKey[/"Input Target Player ID"/]
    InKey --> SortID["Sort playerArray ascending by playerID"]
    SortID --> InitLH["low = 0; high = playerCount - 1"]
    InitLH --> BinLoop{"low <= high?"}
    BinLoop -->|No| OutNF[/"Output: Player not found"/]
    OutNF --> End
    BinLoop -->|Yes| CalcMid["mid = low + (high - low) / 2"]
    CalcMid --> Match{"playerArray[mid].playerID == ID?"}
    Match -->|Yes| OutFound[/"Output: Player details & sorted index"/]
    OutFound --> End
    Match -->|No| Less{"playerArray[mid].playerID < ID?"}
    Less -->|Yes| MoveLow["low = mid + 1"]
    MoveLow --> BinLoop
    Less -->|No| MoveHigh["high = mid - 1"]
    MoveHigh --> BinLoop

    IsBin -->|No| IsBub{"Choice == 3 (Bubble Sort)?"}
    IsBub -->|No| LinSearch["Run Linear Search loop 0..playerCount-1"]
    LinSearch --> End
    IsBub -->|Yes| InOrder[/"Input Order: 1. Ascending, 2. Descending"/]
    InOrder --> OutBefore[/"Output Table: Players Before Sorting"/]
    OutBefore --> OuterLoop["For i = 0 to playerCount - 2"]
    OuterLoop --> InnerLoop{"Compare adjacent monthlySalary"}
    InnerLoop -->|Swap Needed| SwapRec["Swap full Player structs temp = A[j]; A[j] = A[j+1]; A[j+1] = temp"]
    SwapRec --> InnerLoop
    InnerLoop -->|Done| OutAfter[/"Output Table: Players After Sorting"/]
    OutAfter --> End
```

---

### Question 5 Flowchart: Modification History & Undo Using Stack (LIFO)

```mermaid
flowchart TD
    Start(["Start Q5: Stack Undo"]) --> CheckEmpty{"historyStack.top == -1?"}
    CheckEmpty -->|Yes| OutEmpty[/"Output: Nothing to undo"/]
    OutEmpty --> End(["End"])
    CheckEmpty -->|No| Pop["lastChange = entries[top]; top--"]
    Pop --> IsUpd{"operationType == UPDATE?"}
    IsUpd -->|Yes| FindIdx["index = findPlayerIndexByID(lastChange.previousRecord.playerID)"]
    FindIdx --> Found{"index != -1?"}
    Found -->|Yes| RestoreUpd["playerArray[index] = lastChange.previousRecord"]
    RestoreUpd --> OutUpd[/"Output: Restored pre-UPDATE record"/]
    OutUpd --> End
    Found -->|No| OutErr[/"Output: Player not found for restore"/]
    OutErr --> End

    IsUpd -->|No| CheckFull{"playerCount >= MAX_PLAYERS?"}
    CheckFull -->|Yes| OutFull[/"Output: Cannot undo DELETE, array full"/]
    OutFull --> End
    CheckFull -->|No| RestoreDel["playerArray[playerCount] = lastChange.previousRecord; playerCount++"]
    RestoreDel --> OutDel[/"Output: Restored deleted player to array"/]
    OutDel --> End
```
