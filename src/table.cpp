#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <vector>
#include "table.hpp"
#include "parser.hpp"
#include "row.hpp"

std::uint8_t* row_slot(Table &table, std::size_t row_num) {
  std::size_t page_num = row_num / ROWS_PER_PAGE;
  if (!table.pages[page_num]) {
    table.pages[page_num] = std::make_unique<std::uint8_t[]>(PAGE_SIZE);
  }
  std::size_t row_offset = row_num % ROWS_PER_PAGE;
  std::size_t byte_offset = row_offset * ROW_SIZE;
  return table.pages[page_num].get() + byte_offset;
}

ExecuteResult execute_insert(const Statement &statement, Table &table) {
  if (table.num_rows >= TABLE_MAX_ROWS) {
    return ExecuteResult::TableFull;
  }
  std::uint8_t* slot = row_slot(table, table.num_rows);
  serialize_row(statement.row_to_insert, slot);
  table.num_rows++;
  return ExecuteResult::Success;
}

std::vector<Row> select_all_rows(Table &table) {
  std::vector<Row> rows;
  for (std::size_t i = 0; i < table.num_rows; i++) {
    std::uint8_t* slot = row_slot(table, i);
    Row row = deserialize_row(slot);
    rows.push_back(row);
  }
  return rows;
}

ExecuteResult execute_statement(const Statement &statement, Table &table) {
  if (statement.type == StatementType::Insert) {
    return execute_insert(statement, table);
  } else {
    for (const Row& row : select_all_rows(table)) {
      std::cout << "(" << row.id << ", " << row.username << ", " << row.email << ")\n";
    }
  }
  return ExecuteResult::Success;
}
