# Coding Contest Problem Set Manager — CA4 Final Project

**Course:** CAP455 — Object-Oriented Programming using C++  
**Student:** Saurabh Kumar  
**Roll Number:** 12611227  
**Session:** 2026–27  
**Phase:** CA4 — Integrate and Defend (**Final Project**)

## 1. Project Overview

Coding Contest Problem Set Manager is a menu-driven C++ console application used to store and manage coding-contest problem details. Each problem has a unique ID, title, topic, difficulty, points and time limit. The CA4 version integrates the earlier project work and provides complete Create, Read, Update and Delete operations with file persistence.

## 2. Main Features

- **Add Problem:** Add a new problem after validating all fields and checking for a duplicate ID.
- **View All Problems:** Display all saved problems in ascending ID order.
- **Search by ID:** Find and display one problem using its unique ID.
- **Update Problem:** Update the selected problem after confirmation. The original ID is preserved.
- **Delete Problem:** Delete a selected problem only after confirmation.
- **CSV Export:** Export the records to a spreadsheet-friendly CSV file.
- **Show Summary:** Display the total number of records and the Easy/Medium and Hard counts.
- **Binary persistence:** Save records in the fixed-size CA3-compatible binary format.
- **Backup on save:** Preserve the previous data file during replacement.
- **Input validation and exception handling:** Reject invalid values and display understandable error messages.

## 3. CA4 Concepts Demonstrated

- Custom exception class using `std::runtime_error`.
- `try`, `throw` and `catch` for input, validation and file-operation errors.
- Function template and class template.
- STL `vector` and `list` containers.
- STL algorithms `sort`, `find_if` and `count_if`.
- Inheritance and runtime polymorphism through `Problem`, `PracticeProblem` and `ChallengeProblem`.
- Virtual destructor and smart pointers for safe object cleanup.
- Advanced features: binary backup and CSV export.

## 4. Project Files

| File | Purpose |
|---|---|
| `12611227_CAP455_CA4_ProblemSetManager.cpp` | Complete C++ source code |
| `12611227_CAP455_CA3_ProblemSetManager.dat` | Existing CA3 sample data file used by the CA4 application |
| `12611227_CAP455_CA4_Backup.dat` | Backup created during a successful data-file replacement |
| `12611227_CAP455_CA4_Export.csv` | CSV file created by the Export CSV menu option |
| `12611227_CAP455_CA4_Final_Report.pdf` | Final project report |
| `12611227_CAP455_CA4_Final_Report.docx` | Editable copy of the final report |
| `CA4_Test_Evidence.txt` | Summary of CA4 test execution |

Keep the `.cpp` source and `.dat` data file in the same working folder when running the program. The application uses the exact data filename shown above.

## 5. Software Requirements

- A C++11-compatible compiler, such as GCC/MinGW g++.
- Windows, Linux or macOS terminal/command prompt.
- No external libraries are required; the program uses the C++ standard library.

## 6. Compile the Program

Open a terminal or command prompt in the folder containing the source file and run:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic 12611227_CAP455_CA4_ProblemSetManager.cpp -o ProblemSetManager
```

### Run on Windows (MinGW)

```bash
ProblemSetManager.exe
```

If the compiler creates `ProblemSetManager.exe` explicitly, use that filename. In PowerShell, run it with:

```powershell
.\ProblemSetManager.exe
```

### Run on Linux or macOS

```bash
./ProblemSetManager
```

## 7. Menu Options

When the program starts, it displays the following menu:

| Choice | Operation |
|---:|---|
| 1 | Add Problem |
| 2 | View All Problems |
| 3 | Search by ID |
| 4 | Update Problem |
| 5 | Delete Problem |
| 6 | Export CSV |
| 7 | Show Summary |
| 0 | Exit |

Enter the menu number and follow the prompts. For Update and Delete, the selected record is displayed and the operation proceeds only when `Y` is entered at the confirmation prompt. Any other response cancels the operation.

## 8. Data Validation Rules

| Field | Validation |
|---|---|
| Problem ID | 1 to 9999; must be unique |
| Title | Required; maximum 50 characters |
| Topic | Required; maximum 30 characters |
| Difficulty | `Easy`, `Medium` or `Hard` |
| Points | 10 to 1000 |
| Time limit | 1 to 10 seconds |

## 9. Data File and Backup Behaviour

The program reads `12611227_CAP455_CA3_ProblemSetManager.dat` when it starts. It retains the CA3 fixed-size record layout of 104 bytes per record. The source includes a compile-time size check to help prevent incompatible record layouts.

When a change is saved, the application writes the complete updated collection to a temporary file first. It then preserves the previous data file as `12611227_CAP455_CA4_Backup.dat` before replacing the main data file. Run only one copy of the application at a time while modifying the data file.

If the data file is not present on the first run, the program starts with an empty collection. The data file is created when the first valid problem is saved.

## 10. Testing

The application should be checked using normal, invalid and boundary inputs. Suggested demonstration checks include:

1. View the supplied sample records.
2. Search for an existing ID and a non-existing ID.
3. Add a new record and try adding the same ID again.
4. Update a record and confirm that its ID does not change.
5. Cancel an update and confirm that the record remains unchanged.
6. Delete a record with confirmation and test cancellation as well.
7. Export the records to CSV and open the CSV file in spreadsheet software.
8. Enter an invalid menu choice or invalid field value and observe the error message.
9. Exit and restart the application to verify that saved records remain available.

See `CA4_Test_Evidence.txt` for the recorded CA4 test summary included with this submission.

## 11. Suggested Repository Structure

```text
12611227_CAP455_CA4/
├── README.md
├── src/
│   └── 12611227_CAP455_CA4_ProblemSetManager.cpp
├── data/
│   └── 12611227_CAP455_CA3_ProblemSetManager.dat
├── docs/
│   ├── 12611227_CAP455_CA4_Final_Report.pdf
│   └── 12611227_CAP455_CA4_Final_Report.docx
└── tests/
    └── CA4_Test_Evidence.txt
```

Run the executable from the project root (or update the data-file path in the source if you choose another working directory), because the data, backup and CSV filenames are relative to the current working directory.

## 12. Academic Integrity and Viva Preparation

This is an individual academic project. The student should read and understand the source code, test the application on the assessment computer, and be prepared to explain and modify the submitted code during the individual viva. Any use of AI tools, books or online documentation should be disclosed according to the faculty's instructions.
