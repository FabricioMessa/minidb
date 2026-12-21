#include "gtest/gtest.h"
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <gtest/gtest.h>
#include <vector>
#include "parser.hpp"
#include "row.hpp"
#include "table.hpp"

TEST(TableTest, InsertAcrossMultiplePagesAndSelect) {
  Table table;
  for (std::uint8_t i = 0; i < 20; i++) {
    Statement stmt{StatementType::Insert, Row{i, "user", "u@ucsp.pe"}};
    EXPECT_EQ(execute_insert(stmt, table), ExecuteResult::Success);
  }
  std::vector<Row> rows = select_all_rows(table);
  ASSERT_EQ(rows.size(), 20);
  EXPECT_EQ(rows[0].id, 0u);
  EXPECT_EQ(rows[19].id, 19u);
}

TEST(TableTest, ReturnsTableFullWhenCapacityExceeded) {
  Table table;
  for (std::uint32_t i = 0; i < TABLE_MAX_ROWS; i++) {
    Statement stmt{StatementType::Insert, Row{i, "user", "u@ucsp.pe"}};
    ASSERT_EQ(execute_insert(stmt, table), ExecuteResult::Success);  
  }
  Statement extra{StatementType::Insert, Row{1, "user", "u@ucsp.pe"}};
  EXPECT_EQ(execute_insert(extra, table), ExecuteResult::TableFull);
}
