#pragma once
#include <string>
#include <vector>

enum class TokenType {
	KeywordSelect,
	KeywordInsert,
	KeywordInto,
	KeywordValues,
	KeywordFrom, 
	KeywordWhere,
	KeywordAnd,
	Identifier,
	Number,
	String,
	Asterisk,
	Comma,
	LParen,
	RParen, 
	Semicolon,
	Equal,
	Less, 
	Greater,
	Invalid
};

struct Token {
	TokenType type;
	std::string lexeme;
};

std::vector<Token> tokenize(const std::string& input);
