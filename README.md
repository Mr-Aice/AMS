# Admission Management System (DSA, C++)

A console-based university admission management project in C++ that demonstrates data structures and file-based persistence for a full pre-admission and post-admission workflow.

The system supports applicant intake, merit calculation, merit-wise sorting using Binary Search Trees (BST), category-wise filtering, merit list generation, applicant slip generation, and email list export for selected candidates.

## Project Status

- Type: Academic/DSA project
- Platform: Windows-focused
- Language: C++
- Persistence: Plain text CSV-like files
- Build style: Single translation unit (`main.cpp`) including headers and date `.cpp` files

## Repository Layout

```text
.
|- AMS/
|  |- main.cpp
|  |- main.exe
|  |- Applicants_Slips/
|  |- Date/
|  |  |- admdate.cpp
|  |  |- birthdate.cpp
|  |  |- datesave.cpp
|  |- General_Merit_lists/
|  |- Merit_lists/
|  |- Saved_data/
|  |  |- AllApplicantData.txt
|  |  |- Sub_files/
|  |- Selected_Emails/
|  |- System_Files/
|     |- adminchecks.h
|     |- student.h
|     |- variables.h
|- AMS.rar
|- AMS(without inline comments).rar
```

## Core Features

- Admin login protected pre-admission and post-admission consoles
- Applicant data intake with validation:
	- CNIC format and duplicate checks
	- Age eligibility checks from date of birth
	- Test score and marks thresholds
	- Province/gender/phone/email field capture
- Merit calculation based on SSC, HSSC, test score, Hafiz bonus, and gap-year penalty
- Main merit BST for all applicants (`stdtree`)
- CNIC-to-merit search BST (`dtree`)
- 20 category trees for department + quota combinations:
	- Departments: IT, Law, BBA, Commerce, English
	- Categories: Open, Reserved, Sports, Province
- List/document generation:
	- Applicant slips in `Applicants_Slips/`
	- General merit lists in `General_Merit_lists/`
	- Selected merit lists in `Merit_lists/`
	- Selected candidate email exports in `Selected_Emails/`
- Data load/save from main file and sub-files

## Data Structures Used

- `student` class: applicant record model
- `stdtree` BST: stores full applicant records sorted by merit
- `dtree` BST: maps CNIC to merit and main student address for quick lookup
- `cattree` BST (20 instances): stores category-wise pointers to student nodes sorted by merit

This design avoids duplicating full student objects across categories by storing pointers to a single main-node student record.

## Merit Formula

From source logic:

```cpp
base = ((((0.25 * matric) + inter) * 75) + hafiz_bonus) / ((0.25 * 1100) + 1100)
test_component = (test * 25) / 100
merit = base + test_component - (late_gap_years * 2)
```

Where:

- `hafiz_bonus = 10` if Hafiz flag is selected, else `0`
- Gap years `>= 4` are rejected
- Applicant is further rejected if computed merit `< 60`

## Default Operational Rules

These values are initialized and then configurable during first pre-admission setup:

- Lower age limit: `18`
- Upper age limit: `24`
- Passing marks: `50`

Additional hard checks in input flow:

- Test marks range: `50..100` (or updated passing marks threshold)
- Matric marks range: `363..1100`
- Intermediate marks range: `363..1100`
- Phone format: starts with `3`, length `10` digits

## Login Credentials (Current Code)

Credentials are hardcoded in `main.cpp`:

- Pre-Admission Admin:
	- Username: `mraice`
	- Password: `123`
- Post-Admission Admin:
	- Username: `mrmavia`
	- Password: `123`

## Build and Run

### 1) Prerequisites

- Windows OS (required by `windows.h`, `MessageBox`, and `notepad` shell calls)
- A C++ compiler (recommended: MinGW g++ with C++17 support)

### 2) Build

Open terminal in `AMS/` and run:

```powershell
g++ -std=c++17 -O2 -o main.exe main.cpp
```

Alternative (MSVC Developer Command Prompt):

```bat
cl /EHsc /std:c++17 main.cpp
```

### 3) Run

```powershell
.\main.exe
```

Run from inside the `AMS/` directory so all relative file paths resolve correctly.

## Program Flow (High Level)

1. Start application
2. Choose:
	- Pre-Admission
	- Post-Admission
	- Exit
3. Pre-Admission flow:
	- Login
	- Set closing date and eligibility thresholds (first time)
	- Add applicants
	- Assign departments/categories
	- Generate applicant slips
4. Post-Admission flow:
	- Login
	- Search CNIC + merit
	- Load previous data (main file or sub-files)
	- Generate general merit lists
	- Generate selected merit lists and selected emails
	- Save and exit

## File Outputs and Formats

### Master Dataset

- Path: `AMS/Saved_data/AllApplicantData.txt`
- Format: comma-separated record per line
- Field order (as written by save logic):

```text
cnic,s_o_cnic,age,test,matric,inter,inter_type,hafiz,merit,name,s_o,email,province,city,gender,ph,bld_grp,applied_fields
```

### Category Sub-files

- Path: `AMS/Saved_data/Sub_files/*.txt`
- Per-category backups, e.g. `ito.txt`, `lawr.txt`, `englishp.txt`

### Generated Documents

- Applicant slips: `AMS/Applicants_Slips/<CNIC>.txt`
- General merit lists: `AMS/General_Merit_lists/<category>.txt`
- Selected merit lists: `AMS/Merit_lists/<category>.txt`
- Selected emails: `AMS/Selected_Emails/<category>.txt`

## Important Notes Before Pushing

- The project includes generated/binary files (`main.exe`, output folders, sample data).
- Consider adding a `.gitignore` to avoid committing build artifacts and generated outputs.
- Sample applicant data is present in `Saved_data/AllApplicantData.txt`.
- Credentials are currently hardcoded for demonstration.

Suggested `.gitignore` entries:

```gitignore
# Build artifacts
AMS/*.exe
AMS/*.obj

# Generated outputs
AMS/Applicants_Slips/*.txt
AMS/General_Merit_lists/*.txt
AMS/Merit_lists/*.txt
AMS/Selected_Emails/*.txt

# Optional: keep only template data, ignore local runtime data
# AMS/Saved_data/AllApplicantData.txt
# AMS/Saved_data/Sub_files/*.txt
```

## Known Limitations

- Windows-only dependencies (`windows.h`, `MessageBox`, `system("notepad ...")`)
- Extensive `goto`-based control flow reduces maintainability
- Manual CSV parsing is fragile for commas/special characters in free-text fields
- No database or transactional safety
- No role management or secure credential handling
- Relative path assumptions can break if executable is run from another directory
- Dynamic allocations are only partially cleaned up

## Known Code Quirks

- In `saveToSubFiles()`, English category save calls for reserved/sports appear swapped:
	- `englishs->save("englishr")`
	- `englishr->save("englishs")`

This should be corrected before production use.

## Suggested Improvements

1. Refactor repeated menu/list code into reusable functions.
2. Replace `goto` flow with structured loops/functions.
3. Move credentials to config/environment and hash passwords.
4. Use `std::filesystem` for robust path handling.
5. Replace manual CSV parser with safe parsing utilities.
6. Add unit tests for merit calculation, validation, and loader/saver logic.
7. Migrate persistence to SQLite/PostgreSQL for reliability.
8. Add cross-platform abstractions for UI prompts and file opening.

## Quick Demo Checklist

1. Build and run from `AMS/`.
2. Login to Pre-Admission with `mraice / 123`.
3. Configure dates/limits on first run.
4. Enter at least one applicant and confirm categories.
5. Open Post-Admission with `mrmavia / 123`.
6. Generate one General Merit List and one Selected Merit List.
7. Verify files are created in output folders.
8. Exit so save routines persist data.

## Academic Context

This codebase is strong for demonstrating:

- BST design and traversal
- Multi-index record access (merit index + CNIC index)
- Input validation logic
- Basic report generation and file persistence

It is best treated as a learning/portfolio project and a foundation for a future production-grade admission platform.