# IT Helpdesk Manager

A C console application for managing helpdesk users, IT equipment, and support tickets.

## Features

- User and equipment create, read, update, and delete operations.
- Ticket creation, editing, searching, deletion, and filtering by user, equipment, priority, or status.
- Statistics for ticket totals, status, and priority.
- Text-file persistence for users, equipment, and tickets.
- Linked lists for equipment and tickets.

## Build

From the `IT_Helpdesk_Manager` directory, compile with GCC:

```sh
gcc -std=c99 -Wall -Wextra -Wpedantic main.c users.c equipments.c tickets.c data_files.c input.c ui.c -o helpdesk
```

Run `./helpdesk` on Linux or `helpdesk.exe` on Windows. The root VS Code workspace also has a build task and launch configuration.

## Data

The application reads and writes `users.txt`, `equipments.txt`, and `tickets.txt` beside the C sources. Records use `|`-separated plain text. These runtime files are ignored by Git because they can contain contact details and incident descriptions; a fresh clone starts with empty data files and creates them as records are saved.
