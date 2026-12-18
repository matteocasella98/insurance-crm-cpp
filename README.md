# InsuraPro | Insurance CRM in C++

A command-line application for managing insurance clients and their interaction histories. Search by part of a name, update a phone number or review previous conversations after restarting the program.

## Build and run

Use a C++17 compiler such as Clang or GCC. The application uses only the standard library. Run these commands from the repository root on macOS or Linux.

```sh
c++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o crm
./crm
```

## Try a client workflow

The interface and source comments are in Italian. Start in an empty working directory and use fictional data.

| Menu | Action | Example input |
| --- | --- | --- |
| 1 | Add a client | Enter `Ada`, `Rossi` and `0000000000` on separate lines. |
| 2, 3 | List clients or search by first or last name | Search for `ross` and note the client ID. Matching ignores case. |
| 6 | Log an interaction | Enter the ID, `Email`, `15-10-2026` and `Demo policy`. |
| 8, 0 | Save, or save and exit | Exit with `0` and restart with `./crm`. |
| 7 | Review the history | Enter the ID to retrieve the email you saved. |
| 4, 5 | Edit or delete by ID | When editing, press Enter to keep a field unchanged. |

The supported interaction types are `Appuntamento`, `Contratto`, `Telefonata`, `Email`, `Assistenza` and `Altro`.

## Design and limitations

[main.cpp](main.cpp) defines three classes. Each `Cliente` owns a list of `Interazione` records. `CRM` manages the client collection, assigns numeric IDs and restores the next ID from the largest one in the saved file.

- The program loads `crm_data.txt` from the working directory on startup. It writes plain text, so keep real client data out of this demo. Git ignores the data file.
- The storage format uses `|` as a separator. Avoid that character in free-text fields.
- Phone numbers must contain ten digits. The date check enforces the DD-MM-YYYY pattern but accepts impossible calendar dates.

Matteo Casella · ProfessionAI coursework · AI Engineering track
