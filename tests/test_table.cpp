#include "gtest/gtest.h"
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <gtest/gtest.h>
#include <vector>
#include "parser.hpp"
#include "row.hpp"
#include "table.hpp"
#include <cstdio>
#include "cursor.hpp"

TEST(TableTest, InsertAcrossMultiplePagesAndSelect) {
  std::remove("/tmp/minidb_t1.db");
  Table table("/tmp/minidb_t1.db");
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
  std::remove("/tmp/minidb_t1.db");
  Table table("/tmp/minidb_t1.db");
  for (std::uint32_t i = 0; i < TABLE_MAX_ROWS; i++) {
    Statement stmt{StatementType::Insert, Row{i, "user", "u@ucsp.pe"}};
    ASSERT_EQ(execute_insert(stmt, table), ExecuteResult::Success);  
  }
  Statement extra{StatementType::Insert, Row{1, "user", "u@ucsp.pe"}};
  EXPECT_EQ(execute_insert(extra, table), ExecuteResult::TableFull);
}

TEST(TableTest, PersistsRowsAcrossRestart) {
  const std::string path = "/tmp/minidb_persist.db";
  std::remove(path.c_str());
  {
    Table table(path);
    Statement first{StatementType::Insert, Row{1, "fabricio", "fabricio@ucsp.pe"}};
    Statement second{StatementType::Insert, Row{2, "ada", "ada@ucsp.pe"}};
    ASSERT_EQ(execute_insert(first, table), ExecuteResult::Success);
    ASSERT_EQ(execute_insert(second, table), ExecuteResult::Success);
  } 
  Table reopened(path);
  std::vector<Row> rows = select_all_rows(reopened);
  ASSERT_EQ(rows.size(), 2u);
  EXPECT_EQ(rows[0].id, 1u);
  EXPECT_EQ(std::string(rows[0].username), "fabricio");
  EXPECT_EQ(rows[1].id, 2u);
  EXPECT_EQ(std::string(rows[1].username), "ada");
}

TEST(TableTest, CursorHandlesEmptyAndAdvance) {
  const std::string path = "/tmp/minidb_cursor.db";
  std::remove(path.c_str());
  Table table(path);
  EXPECT_TRUE(table_start(table).end_of_table);
  Statement first{StatementType::Insert, Row{1, "fabricio", "fabricio@ucsp.pe"}};
  Statement second{StatementType::Insert, Row{2, "ada", "ada@ucsp.pe"}};
  ASSERT_EQ(execute_insert(first, table), ExecuteResult::Success);
  ASSERT_EQ(execute_insert(second, table), ExecuteResult::Success);
  Cursor c = table_start(table);
  EXPECT_FALSE(c.end_of_table);
  cursor_advance(c);
  cursor_advance(c);
  EXPECT_TRUE(c.end_of_table);
}
