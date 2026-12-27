#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <vector>
#include "table.hpp"
#include "parser.hpp"
#include "row.hpp"
#include "pager.hpp"
#include "cursor.hpp"

Table::Table(const std::string& filename) {
  pager = std::make_unique<Pager>(filename);
  std::size_t num_full_pages = pager->file_length / PAGE_SIZE;
  std::size_t remaining_bytes = pager->file_length % PAGE_SIZE;
  num_rows = (num_full_pages * ROWS_PER_PAGE) + (remaining_bytes / ROW_SIZE);
}

Table::~Table() {
  close();
}

void Table::close() {
  if (!pager) {
    return;
  }
  std::size_t num_full_pages = num_rows / ROWS_PER_PAGE;
  for (std::size_t i = 0; i < num_full_pages; i++) {
    if (pager->pages[i]) {
      pager->flush(i, PAGE_SIZE);
    }
  }
  std::size_t additional_rows = num_rows % ROWS_PER_PAGE;
  if (additional_rows > 0 && pager->pages[num_full_pages]) {
    pager->flush(num_full_pages, additional_rows * ROW_SIZE);
  }
}

std::uint8_t* row_slot(Table &table, std::size_t row_num) {
  std::size_t page_num = row_num / ROWS_PER_PAGE;
  std::uint8_t* page = table.pager->get_page(page_num);
  std::size_t row_offset = row_num % ROWS_PER_PAGE;
  std::size_t byte_offset = row_offset * ROW_SIZE;
  return page + byte_offset;
}

ExecuteResult execute_insert(const Statement &statement, Table &table) {
  if (table.num_rows >= TABLE_MAX_ROWS) {
    return ExecuteResult::TableFull;
  }
  Cursor cursor = table_end(table);
  serialize_row(statement.row_to_insert, cursor_value(cursor));
  table.num_rows++;
  return ExecuteResult::Success;
}

std::vector<Row> select_all_rows(Table &table) {
  std::vector<Row> rows;
  Cursor cursor = table_start(table);
  while (!cursor.end_of_table) {
    rows.push_back(deserialize_row(cursor_value(cursor)));
    cursor_advance(cursor);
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
