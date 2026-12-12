#include "recall/StudyDatabase.hpp"

#include <SDL.h>

#include <filesystem>
#include <stdexcept>
#include <string>

namespace {

std::filesystem::path GetDatabasePath() {
  char* preferencePath = SDL_GetPrefPath("chai-shai", "Recall");
  if (preferencePath == nullptr) {
    throw std::runtime_error(std::string("Could not locate application data directory: ") +
                             SDL_GetError());
  }

  const std::filesystem::path path =
      std::filesystem::path(preferencePath) / "recall.sqlite3";
  SDL_free(preferencePath);
  return path;
}

void CreateSchema(sqlite3* database) {
  constexpr char schema[] = R"sql(
    PRAGMA foreign_keys = ON;
    CREATE TABLE IF NOT EXISTS decks (
      id INTEGER PRIMARY KEY,
      name TEXT NOT NULL UNIQUE,
      created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
    );
    CREATE TABLE IF NOT EXISTS cards (
      id INTEGER PRIMARY KEY,
      deck_id INTEGER NOT NULL REFERENCES decks(id) ON DELETE CASCADE,
      prompt TEXT NOT NULL,
      answer TEXT NOT NULL,
      due_at TEXT NOT NULL,
      interval_days INTEGER NOT NULL DEFAULT 0,
      ease_factor REAL NOT NULL DEFAULT 2.5,
      repetitions INTEGER NOT NULL DEFAULT 0,
      created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
    );
  )sql";

  char* errorMessage = nullptr;
  if (sqlite3_exec(database, schema, nullptr, nullptr, &errorMessage) != SQLITE_OK) {
    const std::string message =
        errorMessage == nullptr ? sqlite3_errmsg(database) : errorMessage;
    sqlite3_free(errorMessage);
    throw std::runtime_error("Could not initialize study database: " + message);
  }
}

}  // namespace

StudyDatabase::StudyDatabase() {
  const std::string filename = GetDatabasePath().string();
  if (sqlite3_open(filename.c_str(), &database_) != SQLITE_OK) {
    const std::string message =
        database_ == nullptr ? "unknown SQLite error" : sqlite3_errmsg(database_);
    sqlite3_close(database_);
    database_ = nullptr;
    throw std::runtime_error("Could not open study database: " + message);
  }

  try {
    CreateSchema(database_);
  } catch (...) {
    sqlite3_close(database_);
    database_ = nullptr;
    throw;
  }
}

StudyDatabase::~StudyDatabase() {
  sqlite3_close(database_);
}

int StudyDatabase::GetDeckCount() const {
  sqlite3_stmt* statement = nullptr;
  if (sqlite3_prepare_v2(database_, "SELECT COUNT(*) FROM decks", -1, &statement,
                        nullptr) != SQLITE_OK) {
    throw std::runtime_error(std::string("Could not read study decks: ") +
                             sqlite3_errmsg(database_));
  }

  const int result = sqlite3_step(statement);
  if (result != SQLITE_ROW) {
    const std::string message = sqlite3_errmsg(database_);
    sqlite3_finalize(statement);
    throw std::runtime_error("Could not count study decks: " + message);
  }

  const int count = sqlite3_column_int(statement, 0);
  sqlite3_finalize(statement);
  return count;
}
