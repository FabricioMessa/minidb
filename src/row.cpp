#include "row.hpp"
#include <algorithm>
#include <cstring>

void serialize_row(const Row& source, std::uint8_t* destination) {
	std::memset(destination, 0, ROW_SIZE);
	std::memcpy(destination + ID_OFFSET, &source.id, ID_SIZE);
	std::size_t username_len = std::min(source.username.size(), USERNAME_SIZE);
	std::memcpy(destination + USERNAME_OFFSET, source.username.data(), username_len);
	std::size_t email_len = std::min(source.email.size(), EMAIL_SIZE);
	std::memcpy(destination + EMAIL_OFFSET, source.email.data(), email_len);
}

Row deserialize_row(const std::uint8_t* source) {
	Row row;
	std::memcpy(&row.id, source + ID_OFFSET, ID_SIZE);
	const char* user_ptr = reinterpret_cast<const char*>(source + USERNAME_OFFSET);
	std::size_t user_len = strnlen(user_ptr, USERNAME_SIZE);
	row.username = std::string(user_ptr, user_len);
	const char* email_ptr = reinterpret_cast<const char*>(source + EMAIL_OFFSET);
	std::size_t email_len = strnlen(email_ptr, EMAIL_SIZE);
	row.email = std::string(email_ptr, email_len);
	return row;
}
