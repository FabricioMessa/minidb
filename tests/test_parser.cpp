#include <gtest/gtest.h>

#include <string>

#include "parser.hpp"
#include "tokenizer.hpp"

TEST(ParserTest, ValidSelect) {
    ParseResult res = parse_statement(tokenize("SELECT * FROM users;"));
    EXPECT_TRUE(res.ok);
    EXPECT_EQ(res.statement.type, StatementType::Select);
}

TEST(ParserTest, ValidInsert) {
    ParseResult res = parse_statement(tokenize("INSERT INTO users VALUES (7, 'fab', 'f@ucsp.pe');"));
    ASSERT_TRUE(res.ok);
    EXPECT_EQ(res.statement.type, StatementType::Insert);
    EXPECT_EQ(res.statement.row_to_insert.id, 7u);
    EXPECT_EQ(res.statement.row_to_insert.username, "fab");
    EXPECT_EQ(res.statement.row_to_insert.email, "f@ucsp.pe");
}

TEST(ParserTest, RejectsInvalidSyntaxAndUnknownTable) {
    EXPECT_FALSE(parse_statement(tokenize("SELECT * FORM users")).ok);
    EXPECT_FALSE(parse_statement(tokenize("users SELECT *")).ok);
    EXPECT_FALSE(parse_statement(tokenize("SELECT * FROM orders")).ok);
}

TEST(ParserTest, RejectsOversizedUsername) {
    std::string long_name(40, 'a');
    std::string query = "INSERT INTO users VALUES (1, '" + long_name + "', 'a@b.c');";
    ParseResult res = parse_statement(tokenize(query));
    EXPECT_FALSE(res.ok);
}
