# Student Record Manager

A terminal-based C++ application that stores student records in a **circular linked list**. This project is a work in progress.

## Record fields

| Field | Type | Notes |
|---|---|---|
| Register number | `std::string` | No spaces |
| Name | `std::string` | Spaces allowed during initial entry |
| Phone number | `std::string` | No spaces |

## Current features

- Enter any number of student records at startup
- Display the records (see known issues)
- An `insert()` function for adding records at the front, at a given position or at the end. It is not yet called from `main()`.

## Build and run

You need a C++ compiler such as `g++`.

First add this line at the top of `StudentRecordManager.cpp`:

```cpp
#include <limits>
```

Then compile and run:

```bash
g++ -std=c++17 StudentRecordManager.cpp -o student_records
./student_records
```

On Windows, run `student_records.exe`.

## Usage

```
Enter the number of students record you want to enter : 2
Enter the Register number of the student : R1
Enter the Name of the student : Asha Rao
Enter the Phone number of the student : 111
...
Records entered successfully!!!
```

Records are printed as `Name RegisterNumber Phone`.

## How it works

Each `Node` holds one record and a pointer to the next node. The last node points back to `head`, which closes the circle.

| Function | Purpose |
|---|---|
| `create()` | Builds the list from user input |
| `traverse()` | Prints the records |
| `insert()` | Adds a record to an existing list |

## Known issues

- `<limits>` is not included, so compilation can fail.
- `traverse()` skips the last record, and prints nothing if there is only one.
- "Front" insert does not update `head`, so the record ends up at the end.
- Menu option 3 is labelled "Delete" but adds a record at the end.
- `insert()` reads names with `std::cin >>`, so names containing spaces break the input.
- Some nodes are allocated and never freed (memory leaks).

## Roadmap

- [ ] Fix the known issues
- [ ] Add a main menu
- [ ] Implement deletion
- [ ] Save records to a CSV file
