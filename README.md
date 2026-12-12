# Recall

Recall is an offline-first study companion built with C++20, SDL2, Dear ImGui,
and SQLite. The initial scaffold opens a desktop window and creates a local
database for study decks and flashcards.

## Requirements

- CMake 3.24 or newer
- A C++20 compiler
- SDL2 development files
- SQLite3 development files
- Git (CMake fetches the pinned Dear ImGui source during configuration)

On Ubuntu, install the system dependencies with:

```sh
sudo apt-get install build-essential cmake libsdl2-dev libsqlite3-dev
```

## Build and run

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/recall
```

The database is stored in the operating system's per-user application data
directory. The first implementation milestone is deck and flashcard management;
review scheduling and study history will build on that foundation.
