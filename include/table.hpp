#pragma once
#include "parser.hpp"
#include "row.hpp"
#include "pager.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

inline constexpr std::size_t ROWS_PER_PAGE = PAGE_SIZE / ROW_SIZE;
inline constexpr std::size_t TABLE_MAX_ROWS = ROWS_PER_PAGE * TABLE_MAX_PAGES;

enum class ExecuteResult {
  Success,
  TableFull
};

struct Table {
  std::size_t num_rows = 0;
  std::unique_ptr<Pager> pager;
  explicit Table(const std::string& filename);
  ~Table();
  void close();
};

std::uint8_t* row_slot(Table& table, std::size_t row_num);
ExecuteResult execute_insert(const Statement& statement, Table& table);
std::vector<Row> select_all_rows(Table& table);
ExecuteResult execute_statement(const Statement& statement, Table& table);
