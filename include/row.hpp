#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

inline constexpr std::size_t ID_SIZE = sizeof(std::uint32_t), USERNAME_SIZE = 32, EMAIL_SIZE = 255;
inline constexpr std::size_t ID_OFFSET = 0;
inline constexpr std::size_t USERNAME_OFFSET = ID_OFFSET + ID_SIZE;
inline constexpr std::size_t EMAIL_OFFSET = USERNAME_OFFSET + USERNAME_SIZE;
inline constexpr std::size_t ROW_SIZE = ID_SIZE + USERNAME_SIZE + EMAIL_SIZE;

struct Row {
	std::uint32_t id = 0;
	std::string username;
	std::string email;
};

void serialize_row(const Row& source, std::uint8_t* destination);
Row deserialize_row(const std::uint8_t* source);
