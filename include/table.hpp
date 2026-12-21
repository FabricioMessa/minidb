#pragma once
#include "parser.hpp"
#include "row.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

inline constexpr std::size_t PAGE_SIZE = 4096;
inline constexpr std::size_t TABLE_MAX_PAGES = 100;
inline constexpr std::size_t ROWS_PER_PAGE = PAGE_SIZE / ROW_SIZE;
inline constexpr std::size_t TABLE_MAX_ROWS = ROWS_PER_PAGE * TABLE_MAX_PAGES;

enum class ExecuteResult {
  Success,
  TableFull
};

struct Table {
  std::size_t num_rows = 0;
  std::array<std::unique_ptr<std::uint8_t[]>, TABLE_MAX_PAGES> pages{};
};

std::uint8_t* row_slot(Table& table, std::size_t row_num);
ExecuteResult execute_insert(const Statement& statement, Table& table);
std::vector<Row> select_all_rows(Table& table);
ExecuteResult execute_statement(const Statement& statement, Table& table);
