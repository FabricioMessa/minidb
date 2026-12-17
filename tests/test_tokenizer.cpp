#include <gtest/gtest.h>
#include "tokenizer.hpp"
TEST(TokenizerTest, EmptyAndWhitespace) {
	std::vector<Token> tokens = tokenize("	\t\n  ");
	EXPECT_TRUE(tokens.empty());
	EXPECT_TRUE(tokenize("").empty());
}

TEST(TokenizerTest, SelectAllQuery) {
	std::vector<Token> tokens = tokenize("SELECT * FROM users;");
	ASSERT_EQ(tokens.size(), 5);
	EXPECT_EQ(tokens[0].type, TokenType::KeywordSelect);
	EXPECT_EQ(tokens[1].type, TokenType::Asterisk);
	EXPECT_EQ(tokens[2].type, TokenType::KeywordFrom);
	EXPECT_EQ(tokens[3].type, TokenType::Identifier);
	EXPECT_EQ(tokens[3].lexeme, "users");
	EXPECT_EQ(tokens[4].type, TokenType::Semicolon);
}

TEST(TokenizerTest, InsertWithNumbersAndStrings) {
	std::vector<Token> tokens = tokenize("INSERT INTO users VALUES (42, 'fab', 'fab@ucsp.pe');");
	ASSERT_EQ(tokens.size(), 12);
	EXPECT_EQ(tokens[0].type, TokenType::KeywordInsert);
	EXPECT_EQ(tokens[1].type, TokenType::KeywordInto);
	EXPECT_EQ(tokens[2].type, TokenType::Identifier);
	EXPECT_EQ(tokens[2].lexeme, "users");
	EXPECT_EQ(tokens[3].type, TokenType::KeywordValues);
	EXPECT_EQ(tokens[4].type, TokenType::LParen);
	EXPECT_EQ(tokens[5].type, TokenType::Number);
	EXPECT_EQ(tokens[5].lexeme, "42");
	EXPECT_EQ(tokens[6].type, TokenType::Comma);
	EXPECT_EQ(tokens[7].type, TokenType::String);
	EXPECT_EQ(tokens[7].lexeme, "fab");
	EXPECT_EQ(tokens[8].type, TokenType::Comma);
	EXPECT_EQ(tokens[9].type, TokenType::String);
	EXPECT_EQ(tokens[9].lexeme, "fab@ucsp.pe");
	EXPECT_EQ(tokens[10].type, TokenType::RParen);
	EXPECT_EQ(tokens[11].type, TokenType::Semicolon);
}

TEST(TokenizerTest, CaseInsensitiveKeywordsAndIdentifiers) {
	std::vector<Token> tokens = tokenize("select user_1 from selected where id > 5 and id < 10");
	ASSERT_EQ(tokens.size(), 12);
	EXPECT_EQ(tokens[0].type, TokenType::KeywordSelect);
	EXPECT_EQ(tokens[1].type, TokenType::Identifier);
	EXPECT_EQ(tokens[1].lexeme, "user_1");
	EXPECT_EQ(tokens[2].type, TokenType::KeywordFrom);
	EXPECT_EQ(tokens[3].type, TokenType::Identifier);
	EXPECT_EQ(tokens[3].lexeme, "selected");
	EXPECT_EQ(tokens[4].type, TokenType::KeywordWhere);
	EXPECT_EQ(tokens[5].type, TokenType::Identifier);
	EXPECT_EQ(tokens[5].lexeme, "id");
	EXPECT_EQ(tokens[6].type, TokenType::Greater);
	EXPECT_EQ(tokens[7].type, TokenType::Number);
	EXPECT_EQ(tokens[7].lexeme, "5");
	EXPECT_EQ(tokens[8].type, TokenType::KeywordAnd);
	EXPECT_EQ(tokens[9].type, TokenType::Identifier);
	EXPECT_EQ(tokens[9].lexeme, "id");
	EXPECT_EQ(tokens[10].type, TokenType::Less);
	EXPECT_EQ(tokens[11].type, TokenType::Number);
	EXPECT_EQ(tokens[11].lexeme, "10");
}

TEST(TokenizerTest, UnterminatedStringProducesInvalidToken) {
	std::vector<Token> tokens = tokenize("SELECT 'unclosed");
	ASSERT_EQ(tokens.size(), 2);
	EXPECT_EQ(tokens[0].type, TokenType::KeywordSelect);
	EXPECT_EQ(tokens[1].type, TokenType::Invalid);
}

TEST(TokenizerTest, UnknownCharactersProduceInvalidTokens) {
	std::vector<Token> tokens = tokenize("@ $");
	ASSERT_EQ(tokens.size(), 2);
	EXPECT_EQ(tokens[0].type, TokenType::Invalid);
	EXPECT_EQ(tokens[1].type, TokenType::Invalid);
}
