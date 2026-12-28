#pragma once
#include <cstddef>
#include <cstdint>
#include "pager.hpp"
#include "row.hpp"

enum class NodeType : std::uint8_t {
  Internal = 0,
  Leaf = 1
};

inline constexpr std::size_t NODE_TYPE_SIZE = sizeof(std::uint8_t);
inline constexpr std::size_t NODE_TYPE_OFFSET = 0;
inline constexpr std::size_t IS_ROOT_SIZE = sizeof(std::uint8_t);
inline constexpr std::size_t IS_ROOT_OFFSET = NODE_TYPE_SIZE;
inline constexpr std::size_t PARENT_POINTER_SIZE = sizeof(std::uint32_t);
inline constexpr std::size_t PARENT_POINTER_OFFSET = IS_ROOT_OFFSET + IS_ROOT_SIZE;
inline constexpr std::size_t COMMON_NODE_HEADER_SIZE = NODE_TYPE_SIZE + IS_ROOT_SIZE + PARENT_POINTER_SIZE;

inline constexpr std::size_t LEAF_NODE_NUM_CELLS_SIZE = sizeof(std::uint32_t);
inline constexpr std::size_t LEAF_NODE_NUM_CELLS_OFFSET = COMMON_NODE_HEADER_SIZE;
inline constexpr std::size_t LEAF_NODE_NEXT_LEAF_SIZE = sizeof(std::uint32_t);
inline constexpr std::size_t LEAF_NODE_NEXT_LEAF_OFFSET = LEAF_NODE_NUM_CELLS_OFFSET + LEAF_NODE_NUM_CELLS_SIZE;
inline constexpr std::size_t LEAF_NODE_HEADER_SIZE = COMMON_NODE_HEADER_SIZE + LEAF_NODE_NUM_CELLS_SIZE + LEAF_NODE_NEXT_LEAF_SIZE;
inline constexpr std::size_t LEAF_NODE_KEY_SIZE = sizeof(std::uint32_t);
inline constexpr std::size_t LEAF_NODE_KEY_OFFSET = 0;
inline constexpr std::size_t LEAF_NODE_VALUE_SIZE = ROW_SIZE;
inline constexpr std::size_t LEAF_NODE_VALUE_OFFSET = LEAF_NODE_KEY_OFFSET + LEAF_NODE_KEY_SIZE;
inline constexpr std::size_t LEAF_NODE_CELL_SIZE = LEAF_NODE_KEY_SIZE + LEAF_NODE_VALUE_SIZE;
inline constexpr std::size_t LEAF_NODE_SPACE_FOR_CELLS = PAGE_SIZE - LEAF_NODE_HEADER_SIZE;
inline constexpr std::size_t LEAF_NODE_MAX_CELLS = LEAF_NODE_SPACE_FOR_CELLS / LEAF_NODE_CELL_SIZE;
inline constexpr std::size_t LEAF_NODE_RIGHT_SPLIT_COUNT = (LEAF_NODE_MAX_CELLS + 1) / 2;
inline constexpr std::size_t LEAF_NODE_LEFT_SPLIT_COUNT = (LEAF_NODE_MAX_CELLS + 1) - LEAF_NODE_RIGHT_SPLIT_COUNT;

inline constexpr std::size_t INTERNAL_NODE_NUM_KEYS_SIZE = sizeof(std::uint32_t);
inline constexpr std::size_t INTERNAL_NODE_NUM_KEYS_OFFSET = COMMON_NODE_HEADER_SIZE;
inline constexpr std::size_t INTERNAL_NODE_RIGHT_CHILD_SIZE = sizeof(std::uint32_t);
inline constexpr std::size_t INTERNAL_NODE_RIGHT_CHILD_OFFSET = INTERNAL_NODE_NUM_KEYS_OFFSET + INTERNAL_NODE_NUM_KEYS_SIZE;
inline constexpr std::size_t INTERNAL_NODE_HEADER_SIZE = COMMON_NODE_HEADER_SIZE + INTERNAL_NODE_NUM_KEYS_SIZE + INTERNAL_NODE_RIGHT_CHILD_SIZE;
inline constexpr std::size_t INTERNAL_NODE_CHILD_SIZE = sizeof(std::uint32_t);
inline constexpr std::size_t INTERNAL_NODE_KEY_SIZE = sizeof(std::uint32_t);
inline constexpr std::size_t INTERNAL_NODE_CELL_SIZE = INTERNAL_NODE_CHILD_SIZE + INTERNAL_NODE_KEY_SIZE;
inline constexpr std::size_t INTERNAL_NODE_MAX_CELLS = (PAGE_SIZE - INTERNAL_NODE_HEADER_SIZE) / INTERNAL_NODE_CELL_SIZE;

static_assert(LEAF_NODE_HEADER_SIZE == 14);
static_assert(LEAF_NODE_MAX_CELLS == 13);
static_assert(LEAF_NODE_HEADER_SIZE + LEAF_NODE_MAX_CELLS * LEAF_NODE_CELL_SIZE <= PAGE_SIZE);
