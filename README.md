# Firewall Management System

A console-based Firewall Management System developed in **C++** using **Object-Oriented Programming (OOP)** concepts. This project simulates basic firewall operations by managing network traffic rules, allowing or blocking connections based on IP addresses, port numbers and protocols.

The system provides an interactive menu to manage firewall rules, check network traffic, maintain activity logs and store data permanently using file handling.

---

## 1. Project Overview

The Firewall Management System allows users to create and manage network traffic rules through a command-line interface.

Each firewall rule contains:

- Rule ID
- IP Address
- Port Number
- Protocol (TCP/UDP)
- Action (ALLOW/BLOCK)

When a user checks network traffic, the system compares the entered IP address, port and protocol against the saved firewall rules and makes an ALLOW or BLOCK decision.

The system also uses file handling to save firewall rules and maintain activity history, ensuring that saved rules remain available after the program closes.

---

## 2. Features

The system provides the following features:

| No. | Feature | Description |
|---|---|---|
| 1 | Add Firewall Rule | Create new ALLOW or BLOCK rules. |
| 2 | Display All Rules | View all saved firewall rules. |
| 3 | Search Rule | Search rules using Rule ID or IP Address. |
| 4 | Update Rule | Modify an existing firewall rule. |
| 5 | Delete Rule | Remove an existing firewall rule. |
| 6 | Check Network Traffic | Evaluate traffic and determine whether to ALLOW or BLOCK it. |
| 7 | View Activity Log | Display previously recorded rule operations and traffic decisions. |
| 8 | Exit | Close the program. |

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
- Backup and restoration of firewall data.
- Activity logging and history tracking.

---

## 3. Object-Oriented Programming Concepts

This project demonstrates the following OOP concepts:

| OOP Concept | Implementation |
|---|---|
| Classes and Objects | Five classes are used to organize the system. |
| Encapsulation | Data members are protected or private, with public functions providing access. |
| Inheritance | AllowRule and BlockRule inherit from FirewallRule. |
| Hierarchical Inheritance | Two derived classes inherit from one base class. |
| Polymorphism | A base-class pointer manages derived-class objects. |
| Function Overriding | Both derived classes override the display() function. |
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

## 4. Technologies Used

- **Programming Language:** C++
- **Programming Concepts:** Object-Oriented Programming
- **Storage:** Text Files
- **File Handling:** C++ File Streams
- **Standard Library:** iostream, string, fstream and sstream
- **Compiler:** GCC (g++)

---

## 5. Project Structure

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
| main.cpp | Starts the application and launches the interactive menu. |
| FirewallManager.cpp | Handles firewall operations, validation, traffic checking and menu management. |
| FirewallRule.cpp | Contains the base class and common firewall rule functionality. |
| AllowRule.cpp | Implements ALLOW rule behavior and security validation. |
| BlockRule.cpp | Implements BLOCK rule behavior and security validation. |
| FileHandler.cpp | Handles reading, writing, backup, restoration and activity logging. |
| firewall.txt | Stores firewall rules permanently. |
| firewall.txt.bak | Stores a backup of firewall rules. |
| activity_log.txt | Stores rule activities and traffic decisions. |

---

## 6. File Handling System

File handling is used to maintain permanent storage of firewall rules and activity history.

The project uses three text files:

| File | Purpose |
|---|---|
| firewall.txt | Stores all current firewall rules. |
| firewall.txt.bak | Stores a backup before firewall rules are updated in the file. |
| activity_log.txt | Stores rule operations and traffic decisions. |

### File Handling Operations

**Reading Files**

The `ifstream` class is used to read saved firewall rules and activity history.

**Writing Files**

The `ofstream` class is used to save firewall rules.

**Appending Data**

The `ios::app` mode is used to add new activity records without removing previous history.

**Overwriting Data**

The `ios::trunc` mode is used when saving the current collection of firewall rules.

**Backup and Restoration**

Before saving updated firewall rules, the system creates a backup file. If writing the new rules fails, it attempts to restore the previous data from the backup.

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

## 7. Security and Validation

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

This ensures that traffic without an explicitly matching ALLOW rule is not permitted by the simulation.

---

## 8. Installation and Execution

### Requirements

- C++ compiler (GCC recommended).
- Visual Studio Code or another C++ development environment.
- Terminal or command prompt.

### Step 1: Clone the Repository

```bash
git clone https://github.com/Salman3410/Firewall-Management-System.git
```

### Step 2: Open the Project Folder

```bash
cd Firewall-Management-System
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

On Windows:

```bash
firewall.exe
```

---

## 9. How to Use

After running the program, the interactive menu appears.

### Main Menu

```text
====================================
       FIREWALL MANAGEMENT SYSTEM
====================================

1. Add Firewall Rule
2. Display All Rules
3. Search Rule
4. Update Rule
5. Delete Rule
6. Check Network Traffic
7. View Activity Log
8. Exit

Enter your choice (1-8):
```

### Adding a Firewall Rule

Select option 1 and enter:

```text
Enter Rule ID: 3
Enter IP Address: 192.168.1.20
Enter Port (1-65535): 443
Enter Protocol (TCP/UDP): TCP

1. ALLOW
2. BLOCK

Enter Action: 1

Rule added successfully!
```

### Checking Network Traffic

Select option 6 and provide the requested network details.

The system compares the entered details against saved rules and displays the traffic decision.

### Viewing Activity History

Select option 7 to view previously recorded rule operations and traffic decisions.

Firewall rules are automatically saved, so they remain available when the program is restarted.

---

## 10. Example Activity Log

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

---

## 11. Project Limitations

This project is a basic Firewall Management System simulation developed for educational purposes.

It demonstrates firewall rule management and traffic decision logic but does not directly interact with the operating system's firewall or filter real network packets.

The system currently uses:

- Console-based interaction.
- IPv4 addresses.
- TCP and UDP protocols.
- Local text-file storage.
- A fixed maximum capacity of 100 firewall rules.

---

## 12. Contributors

This project was developed as a collaborative university project.

Add the names and contributions of all five team members below:

| Team Member | Contribution |
|---|---|
| Member 1 | Syed Muhammad Ali Raza |
| Member 2 | Ahad Ali Bhatti |
| Member 3 | Muhammad Salman Saeed |
| Member 4 | Muhammad Omar |
| Member 5 | Muhammad Waleed |

---

## 13. Repository

**GitHub Repository:**

https://github.com/Salman3410/Firewall-Management-System

---

## Disclaimer

This project is intended for educational purposes to demonstrate C++ programming, Object-Oriented Programming, file handling and basic firewall management concepts.

It is not a replacement for a production firewall or a real network security solution.

**Developed using C++ and Object-Oriented Programming.**