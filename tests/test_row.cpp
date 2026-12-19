#include <gtest/gtest.h>
#include "row.hpp"

TEST(RowTest, SerializeAndDeserializeBasicRow) {
	Row original{42, "fabricio", "fab@ucsp.pe"};
	std::uint8_t buffer[ROW_SIZE];
	serialize_row(original, buffer);
	Row restored = deserialize_row(buffer);
	EXPECT_EQ(restored.id, original.id);
	EXPECT_EQ(restored.username, original.username);
	EXPECT_EQ(restored.email, original.email); 
}

TEST(RowTest, MaxLengthFieldsDoNotOverflow) {
	Row original{99, std::string(USERNAME_SIZE, 'a'), std::string(EMAIL_SIZE, 'b')};
	std::uint8_t buffer[ROW_SIZE];
	serialize_row(original, buffer);
	Row restored = deserialize_row(buffer);
	EXPECT_EQ(restored.id, original.id);
	EXPECT_EQ(restored.username, original.username);
	EXPECT_EQ(restored.email, original.email);
}
