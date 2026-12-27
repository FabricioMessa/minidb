#include "cursor.hpp"
#include "row.hpp"
#include "table.hpp"
#include <cstddef>

Cursor table_start(Table &table) {
  return Cursor{&table, 0, table.num_rows == 0};
}

Cursor table_end(Table &table) {
  return Cursor{&table, table.num_rows, true};
}

std::uint8_t* cursor_value(Cursor& cursor) {
  std::size_t page_num = cursor.row_num / ROWS_PER_PAGE;
  std::uint8_t* page = cursor.table->pager->get_page(page_num);
  return page + (cursor.row_num % ROWS_PER_PAGE) * ROW_SIZE;
 }

 void cursor_advance(Cursor &cursor) {
   cursor.row_num++;
   if (cursor.row_num >= cursor.table->num_rows) {
     cursor.end_of_table = true;
   }
 }
