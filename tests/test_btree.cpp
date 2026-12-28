#include <gtest/gtest.h>
#include "btree.hpp"

TEST(BTreeLayoutTest, PageLayoutConstantsFitInPage) {
    EXPECT_EQ(COMMON_NODE_HEADER_SIZE, 6u);
    EXPECT_EQ(LEAF_NODE_CELL_SIZE, 295u);
    EXPECT_EQ(LEAF_NODE_MAX_CELLS, 13u);
    EXPECT_EQ(INTERNAL_NODE_CELL_SIZE, 8u);
    EXPECT_EQ(INTERNAL_NODE_MAX_CELLS, 510u);
}
