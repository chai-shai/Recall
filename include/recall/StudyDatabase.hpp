#pragma once

#include <sqlite3.h>

class StudyDatabase {
 public:
  StudyDatabase();
  ~StudyDatabase();

  StudyDatabase(const StudyDatabase&) = delete;
  StudyDatabase& operator=(const StudyDatabase&) = delete;

  int GetDeckCount() const;

 private:
  sqlite3* database_ = nullptr;
};
