# Student Record Manager

A C++ application that manages student records using a **circular linked list**, with CSV storage and a simple web interface.

## Features

- Store register number, name and phone number
- Save records to `students.csv` and load them again
- Web page to add and view records
- Terminal version with a menu to create or modify the record file

## Project files

| File | Purpose |
|---|---|
| `StudentRecordManager.cpp` | Terminal application |
| `server.cpp` | Web server and front end |
| `httplib.h` | [cpp-httplib](https://github.com/yhirose/cpp-httplib) library |

## Setup (macOS)

Install the compiler tools if you don't have them:

```bash
xcode-select --install
```

If `httplib.h` is missing, download it into the project folder:

```bash
curl -LO https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h
```

## Run the web version

```bash
g++ -std=c++17 server.cpp -o server -pthread
./server
```

Open http://localhost:8080. Press `Ctrl + C` to stop the server.

## Run the terminal version

```bash
g++ -std=c++17 StudentRecordManager.cpp -o student_records
./student_records
```

## How it works

Records are loaded from `students.csv` into a circular linked list, where the last node points back to the first. After an addition, the whole list is written back to the file.

```
RegisterNumber,Name,Phone
"R1","Asha Rao","111"
```

Run only one version at a time, from the project folder. Both write to the same file, and the web server reads it only at startup.

## Known issues

- "Front" insert does not update `head`, so the record ends up at the end.
- Menu option 3 in `insert()` is labelled "Delete" but adds a record.
- `insert()` cannot read names containing spaces.
- Duplicate register numbers are not checked.
- Creating a new file overwrites existing records.

## Roadmap

- [ ] Delete records
- [ ] Search by register number
- [ ] Edit records