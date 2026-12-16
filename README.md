# Firewall Management System (FMS)

A console-based Firewall Management System developed in **C++** using **Object-Oriented Programming (OOP)** concepts.

FMS simulates basic firewall operations by managing network traffic rules and deciding whether connections should be allowed or blocked based on IP addresses, port numbers and protocols.

The system provides an interactive command-line interface, firewall rule management, network traffic inspection, activity logging, input validation and permanent data storage using file handling.

<img width="1365" height="657" alt="Screenshot From 2026-12-15 20-17-41" src="https://github.com/user-attachments/assets/a43cd788-e81d-44bd-a00a-7b199830150d" />

---

## 1. Project Overview

The Firewall Management System allows users to create, manage and evaluate network traffic rules through a command-line interface.

Each firewall rule contains:

- Rule ID
- IP Address
- Port Number
- Protocol (TCP/UDP)
- Action (ALLOW/BLOCK)

When a user checks network traffic, the system compares the entered IP address, port and protocol against the saved firewall rules and produces an ALLOW or BLOCK decision.

FMS also provides persistent storage, automatic rule loading, backup and restoration, and activity history.

The terminal interface uses ANSI colors and a centralized styling system to improve readability and make operations easier to identify.

---

## 2. Features

| No. | Feature | Description |
|---|---|---|
| 1 | Add Firewall Rule | Create new ALLOW or BLOCK rules. |
| 2 | Display All Rules | View all saved firewall rules. |
| 3 | Search Rule | Search using Rule ID or IP Address. |
| 4 | Update Rule | Modify existing firewall rules. |
| 5 | Delete Rule | Remove existing firewall rules. |
| 6 | Check Network Traffic | Evaluate traffic and determine whether to ALLOW or BLOCK it. |
| 7 | View Activity Log | Display previously recorded rule operations and traffic decisions. |
| 8 | Exit | Close the application. |

### Additional Features

- IPv4 address validation.
- Port number validation (1–65535).
- TCP and UDP protocol validation.
- Duplicate Rule ID prevention.
- Duplicate and conflicting traffic rule detection.
- Default Deny Policy.
- BLOCK priority during traffic evaluation.
- Automatic saving of firewall rules.
- Automatic loading of previously saved rules.
- Automatic backup and restoration of firewall data.
- Activity logging and history tracking.
- Input validation and error handling.
- Color-coded terminal interface.
- Centralized terminal color management.
- Formatted rule display.
- Color-coded activity history.

---

## 3. Terminal Interface and Color System

FMS uses ANSI escape sequences to provide a consistent and readable command-line experience.

The terminal color definitions are centralized in `TerminalColors.h`, allowing different project files to use the same styling functions.

### Color Scheme

| Color | Usage |
|---|---|
| Cyan | ASCII branding, section headings and numbered options |
| White | Option descriptions, input prompts and general information |
| Green | Successful operations and ALLOW decisions |
| Red | Errors, rejected operations and BLOCK decisions |
| Yellow | Warnings and important notifications |

### Terminal Styling Conventions

**Numbered Options**

Option numbers appear in cyan, while their descriptions appear in white.

```text
1. Search by ID
2. Search by IP
```

**Input Prompts**

Input prompts use white text for consistent readability.

```text
Choice:
Enter Rule ID:
Enter IP Address:
Enter Destination Port:
Enter Protocol:
```

**Status Indicators**

| Indicator | Meaning |
|---|---|
| [+] | Successful operation |
| [-] | Error or rejected operation |
| [!] | Warning |
| [*] | Information |

### Traffic Decision Colors

- ALLOW decisions are displayed in green.
- BLOCK decisions are displayed in red.

### Activity History Colors

- ALLOWED records are displayed in green.
- BLOCKED records are displayed in red.
- TRAFFIC CHECK records are displayed in white.
- Errors are displayed in red.
- Warnings are displayed in yellow.
- Other activity records are displayed in cyan.

**Note:** ANSI escape sequences are used only for terminal presentation. They are not stored in `firewall.txt` or `activity_log.txt`.

---

## 4. Object-Oriented Programming Concepts

This project demonstrates the following OOP concepts:

| OOP Concept | Implementation |
|---|---|
| Classes and Objects | Five classes organize the system's functionality. |
| Encapsulation | Data members are protected or private, with public functions providing access. |
| Inheritance | AllowRule and BlockRule inherit from FirewallRule. |
| Hierarchical Inheritance | Two derived classes inherit from one base class. |
| Polymorphism | A base-class pointer manages derived-class objects. |
| Function Overriding | Both derived classes override display(). |
| Virtual Functions | The display() function is declared virtual in FirewallRule. |
| Constructors | Default and parameterized constructors initialize objects. |
| Destructors | Objects are cleaned up when they are no longer needed. |
| Dynamic Memory Allocation | The new and delete operators manage rule objects. |

### Inheritance Structure

```text
             FirewallRule
                  |
          -----------------
          |               |
       AllowRule       BlockRule
          |               |
        ALLOW            BLOCK
```

`FirewallRule` is the base class containing common firewall rule properties.

`AllowRule` and `BlockRule` are derived classes that implement their respective security validation, traffic decisions and display functionality.

### Runtime Polymorphism

The system uses a base-class pointer array:

```cpp
FirewallRule* rules[MAX_RULES];
```

The virtual `display()` function allows the program to execute the appropriate derived-class implementation at runtime.

---

## 5. Technologies Used

- **Programming Language:** C++
- **C++ Standard:** C++11
- **Programming Concepts:** Object-Oriented Programming
- **Storage:** Local Text Files
- **File Handling:** C++ File Streams
- **Terminal Styling:** ANSI Escape Sequences
- **Standard Library:** iostream, string, fstream and sstream
- **Compiler:** GCC (g++)

---

## 6. Project Structure

```text
Firewall-Management-System/
│
├── main.cpp
│
├── FirewallManager.cpp
│
├── FirewallRule.cpp
│
├── AllowRule.cpp
│
├── BlockRule.cpp
│
├── FileHandler.cpp
│
├── TerminalColors.h
│
├── firewall.txt
│
├── firewall.txt.bak
│
├── activity_log.txt
│
└── README.md
```

### File Descriptions

| File | Responsibility |
|---|---|
| main.cpp | Starts the application, displays the FMS banner and launches the menu. |
| FirewallManager.cpp | Handles firewall operations, input validation, traffic checking and menu management. |
| FirewallRule.cpp | Contains the base class and common firewall rule functionality. |
| AllowRule.cpp | Implements ALLOW rule behavior and security validation. |
| BlockRule.cpp | Implements BLOCK rule behavior and security validation. |
| FileHandler.cpp | Handles reading, writing, backup, restoration and activity logging. |
| TerminalColors.h | Centralizes ANSI colors and reusable terminal formatting functions. |
| firewall.txt | Stores current firewall rules. |
| firewall.txt.bak | Stores a backup of firewall rules. |
| activity_log.txt | Stores rule activities and traffic decisions. |

---

## 7. File Handling System

File handling maintains permanent storage of firewall rules and activity history.

The system uses three text files:

| File | Purpose |
|---|---|
| firewall.txt | Stores current firewall rules. |
| firewall.txt.bak | Stores a backup before firewall rules are updated. |
| activity_log.txt | Stores rule operations and traffic decisions. |

### File Handling Operations

**Reading Files**

The `ifstream` class reads saved firewall rules and activity history.

**Writing Files**

The `ofstream` class saves firewall rules.

**Appending Data**

The `ios::app` mode adds new activity records without removing previous history.

**Overwriting Data**

The `ios::trunc` mode replaces the existing collection of firewall rules with the current rules.

**Backup and Restoration**

Before saving updated firewall rules, the system creates a backup file. If writing the new rules fails, it attempts to restore the previous data from the backup.

**Terminal Log Formatting**

Activity records are stored as plain text. Terminal colors are applied when displaying the records, keeping the stored data compatible with the existing file format.

### Firewall Rule Storage Format

Rules are stored in a pipe-delimited format:

```text
RuleID|IPAddress|Port|Protocol|Action
```

Example:

```text
1|192.168.1.10|80|TCP|ALLOW
2|10.0.0.5|22|TCP|BLOCK
```

---

## 8. Security and Validation

The system includes several validation and rule-management mechanisms to maintain consistent firewall configurations.

| Security Mechanism | Description |
|---|---|
| IPv4 Validation | Checks that the IP address contains four valid numeric octets. |
| Port Validation | Accepts port numbers from 1 to 65535. |
| Protocol Validation | Allows only TCP and UDP protocols. |
| Rule ID Validation | Prevents duplicate Rule IDs. |
| Duplicate Detection | Rejects duplicate rules for the same IP, port and protocol. |
| Conflict Detection | Rejects conflicting ALLOW and BLOCK rules for the same traffic details. |
| Default Deny Policy | Blocks traffic when no matching ALLOW rule exists. |
| BLOCK Priority | Gives a matching BLOCK rule priority during traffic evaluation. |
| File Backup | Maintains a backup of firewall rules before saving changes. |
| Input Validation | Rejects invalid or empty user input. |

### Default Deny Policy

The system follows a Default Deny approach.

If no matching ALLOW rule is found, the traffic is blocked.

Example:

```text
IP Address: 192.168.1.20
Port: 443
Protocol: TCP

Decision: BLOCK
Reason: Default deny policy
```

The system also gives a matching BLOCK rule priority during traffic evaluation.

---

## 9. Installation and Execution

### Requirements

- C++ compiler (GCC recommended).
- Visual Studio Code or another C++ development environment.
- Terminal or command prompt.
- ANSI-compatible terminal for colored output.

### Step 1: Clone the Repository

```bash
git clone https://github.com/Salman3410/Firewall-Management-System.git
```

### Step 2: Open the Project Folder

```bash
cd Firewall-Management-System
```

To use the development branch:

```bash
git checkout development
```

### Step 3: Compile the Program

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o firewall
```

**Important:** Compile only `main.cpp` because the other `.cpp` implementation files are included through the project source files.

### Step 4: Run the Program

On Linux or macOS:

```bash
./firewall
```

On Windows with MinGW:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o firewall.exe
firewall.exe
```

---

## 10. How to Use

After running the program, the FMS startup banner and interactive menu appear.

### Main Menu

```text
========================================
              MAIN MENU
========================================

1. Add Firewall Rule
2. Display All Rules
3. Search Rule
4. Update Rule
5. Delete Rule
6. Check Network Traffic
7. View Activity Log
8. Exit

FMS > Enter your choice (1-8):
```

The actual terminal uses the color scheme described in Section 3.

### Adding a Firewall Rule

Select option 1 and enter the requested information.

```text
Enter Rule ID: 3
Enter IP Address: 192.168.1.20
Enter Port (1-65535): 443
Enter Protocol (TCP/UDP): TCP

1. ALLOW
2. BLOCK

Choice: 1

[+] Rule added successfully!
```

### Searching for a Firewall Rule

Select option 3.

The system supports searching through Rule ID or IP Address.

```text
1. Search by ID
2. Search by IP

Choice: 1

Enter Rule ID: 3
```

### Checking Network Traffic

Select option 6 and provide the requested network details.

The system compares the entered details against saved rules and generates a traffic decision.

```text
========== TRAFFIC DECISION ==========

IP Address : 192.168.1.20
Port       : 443
Protocol   : TCP
Decision   : [+] ALLOW
Reason     : Matching ALLOW rule found.
```

### Viewing Activity History

Select option 7 to view previously recorded rule operations and traffic decisions.

ALLOWED and BLOCKED records are visually distinguished, while TRAFFIC CHECK records use white text.

Firewall rules are automatically saved and loaded when the program restarts.

---

## 11. Example Activity Log

Example records in `activity_log.txt`:

```text
RULE ADDED | ID: 3 | IP: 192.168.1.20 | PORT: 443 | PROTOCOL: TCP | ACTION: ALLOW

TRAFFIC CHECK | IP: 192.168.1.20 | PORT: 443 | PROTOCOL: TCP | DECISION: ALLOW | REASON: Matching ALLOW rule found.
```

The activity log records:

- Rule creation.
- Rule updates.
- Rule deletion.
- Network traffic checks.
- ALLOW and BLOCK decisions.
- Reasons behind traffic decisions.

The activity history is stored in plain text and colored only when displayed in the terminal.

---

## 12. Project Limitations

This project is a Firewall Management System simulation developed for educational purposes.

It demonstrates firewall rule management and traffic decision logic but does not directly interact with the operating system's firewall or filter real network packets.

The system currently uses:

- Console-based interaction.
- IPv4 addresses.
- TCP and UDP protocols.
- Local text-file storage.
- A fixed maximum capacity of 100 firewall rules.
- ANSI escape sequences for terminal styling.

---

## 13. Testing

The following scenarios can be used for manual testing:

| Test Scenario | Expected Result |
|---|---|
| Add a valid ALLOW rule | Rule is saved successfully. |
| Add a valid BLOCK rule | Rule is saved successfully. |
| Enter an invalid IPv4 address | Input is rejected. |
| Enter a port outside the valid range | Input is rejected. |
| Enter an unsupported protocol | Input is rejected. |
| Add an existing Rule ID | Duplicate ID is rejected. |
| Add conflicting traffic details | Conflicting rule is rejected. |
| Check traffic matching an ALLOW rule | Traffic is allowed. |
| Check traffic matching a BLOCK rule | Traffic is blocked. |
| Check traffic without a matching ALLOW rule | Default Deny policy blocks traffic. |
| Restart the application | Previously saved rules are loaded. |
| View activity history | Recorded activities are displayed. |

---

## 14. Contributors

This project was developed as a collaborative university project.

| Team Member | Name |
|---|---|
| Member 1 | Syed Muhammad Ali Raza |
| Member 2 | Ahad Ali Bhatti |
| Member 3 | Muhammad Salman Saeed |
| Member 4 | Muhammad Omar |
| Member 5 | Waleed Abdullah |

---

## 15. Repository

**GitHub Repository:**

https://github.com/Salman3410/Firewall-Management-System

---

## Disclaimer

This project is intended for educational purposes to demonstrate C++ programming, Object-Oriented Programming, file handling, input validation and basic firewall management concepts.

It is not a replacement for a production firewall or a real network security solution.

**Developed using C++ and Object-Oriented Programming.**
