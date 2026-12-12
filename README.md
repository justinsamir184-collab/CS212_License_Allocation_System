# Software License Allocation System

CS212 Data Structures project. A menu-driven C++ program that manages software licenses, assigns them to users, and queues users when no license is free.

## Setup
- Windows 10 or 11
- Visual Studio 2026 Community with the workload **Desktop development with C++**
- Download or clone this repository.

## Compile
1. Open `Source_Code\Project1\Project1.slnx` in Visual Studio. If it does not open, open `Source_Code\Project1\Project1.vcxproj` instead.
2. At the top, choose **Debug** and **x64**.
3. Press **Ctrl+F7** (Build Solution).

If you get `fatal error C1010`: Project, Properties, C/C++, Precompiled Headers, choose **Not Using Precompiled Headers**.

## Run
Press **Ctrl+F5** (Debug, Start Without Debugging). A console window opens with the menu.

## Usage
Type the number of an option and press Enter.

| # | Option | What it does |
|---|--------|--------------|
| 1 | Add license | Adds a license (key and software name) |
| 2 | Delete license | Deletes a license that is not assigned |
| 3 | Update license | Changes the software name of an available license |
| 4 | Search license | Finds a license by key |
| 5 | Display all licenses | Shows the whole inventory |
| 6 | Sort licenses | Sorts the inventory by software name |
| 7 | Display BST | Shows the tree in several orders |
| 8 | Request license | Assigns a free license, or puts the user in the waiting queue |
| 9 | Release license | Frees a license and gives it to the first waiting user |
| 10 | Revoke last assignment | Takes back the most recent assignment |
| 11 | View waiting queue | Shows the users waiting |
| 12 | View assignment history | Shows past assignments, newest first |
| 13 | Cancel oldest waiting request | Removes the first user in the queue |
| 14 | Exit | Closes the program |

Notes:
- Keys, software names and user names are converted to upper case.
- Empty or invalid input is rejected and the program asks again.

## Example
Type these lines to try the program:

```
1
ADO-1001
ADOBE
8
Ali
ADOBE
8
Omar
ADOBE
```

Ali gets ADO-1001 and Omar waits in the queue. Choose option 9 and enter `ADO-1001`: the license is released and Omar receives it.

## Team
| Name | Student ID |
|------|------------|
| Justin Samir Farahat | 200066039 |
| Tarek Mohamed Mohamed Elghazaly | 200066998 |
| Yousef Mohamed Adbelmonem | 200067482 |
| Abdalla Ahmed Ibrahim | 200087657 |
| Marwan Mohamed Fahmy | 200087963 |

## Files
- `Source_Code/` has the source code and project files (`Main.cpp` and the headers).
- `Report/` has the report.
- `Screenshots/` has the screenshots.
- `Tests/` has the test cases.
