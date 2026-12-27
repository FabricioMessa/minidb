#pragma once
#include <cstddef>
#include <cstdint>
#include "table.hpp"

struct Cursor {
  Table* table = nullptr;
  std::size_t row_num = 0;
  bool end_of_table = false;
};

Cursor table_start(Table& table);
Cursor table_end(Table& table);
std::uint8_t* cursor_value(Cursor& cursor);
void cursor_advance(Cursor& cursor);
