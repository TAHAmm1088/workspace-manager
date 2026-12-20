# Workspace Manager

Rank tables using Manhattan distance, seating preferences and table type. Reserve seats, swap with a friend or join a queue. A departing student’s friend gets priority, otherwise the first person in line takes the seat.

## Build and run

Use a C++20 compiler and GNU Make on Linux. Run these commands from the project root.

```sh
make
./workspace data/tables.csv data/students.csv < tests/sample.in
```

Use valid student and table IDs from the two CSV files. The tests cover ranking, friend priority, swaps and first-in-first-out replacement.

## Checks

Run `make test` with Python 3 installed. Use `make clean` to remove the binary.

Advanced Programming coursework · University of Tehran
