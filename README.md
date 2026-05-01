# c-systems-programming

C programming exercises and projects from Picsart Academy DevHack.
Topics covered: Computer Architecture, Operating Systems, File Systems,
Memory Management, Data Representation, and System Programming.

## Structure

| Folder | Topics |
|--------|--------|
| 01_basics | Loops, arrays, sorting, functions, matrices |
| 02_data_representation | Bitwise ops, strings, structs |
| 03_os_processes_signals | fork, exec, signals, shared memory |
| 04_file_systems_and_memory | File I/O, pipes, dup2, mmap, dynamic memory |
| 05_system_programming | TCP sockets, poll multiplexing, advanced sockets |

## Build

Each file compiles standalone:
  gcc filename.c -o output

For multi-file tasks (Task_N folders), see the readme.txt inside each.

## Notes

- Written and tested on Linux (Ubuntu)
- Some files use arc4random() which is BSD/macOS — replace with rand() on Linux
- Socket tasks require two terminals (server + client)
