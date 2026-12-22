# IT Helpdesk Manager

A console application for managing helpdesk users, IT equipment, and support tickets.

## Features

- Add, list, search, edit, and delete users.
- Add, list, search, edit, and delete equipment.
- Create, list, search, edit, and delete support tickets.
- Filter tickets by user, equipment, priority, and status.
- View ticket totals by status and priority.
- Store users, equipment, and tickets in text files and reload them at startup.
- Keep equipment and tickets in dynamically allocated linked lists.
- Preserve valid references: a user or equipment item cannot be deleted while a ticket refers to it.

## Build and run

With GCC, from this directory:

```sh
gcc -std=c99 -Wall -Wextra -Wpedantic main.c users.c equipments.c tickets.c data_files.c input.c ui.c -o helpdesk
./helpdesk
```

The VS Code build task uses the same sources. The Code::Blocks project also includes every module and uses the project directory as its working directory.

## Data files

The app reads and writes `users.txt`, `equipments.txt`, and `tickets.txt` in the current project data directory. When started from the workspace's parent directory, it detects `IT_Helpdesk_Manager/users.txt` and stores all three files beside it. Each record is one line, with fields separated by `|`; that character is reserved and rejected in entered text. These runtime data files are ignored by Git because they can contain personal contact details or incident descriptions.
