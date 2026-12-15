#include <cctype>
#include "tokenizer.hpp"

static TokenType classify_word(const std::string& word) {
	std::string upper = word;
	for (char& ch : upper) {
		ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
	}

	if (upper == "SELECT") {
		return TokenType::KeywordSelect;
	} else if (upper == "INSERT") {
		return TokenType::KeywordInsert;
	} else if (upper == "INTO") {
		return TokenType::KeywordInto;
	} else if (upper == "VALUES") {
		return TokenType::KeywordValues;
	} else if (upper == "FROM") {
		return TokenType::KeywordFrom;
	} else if (upper == "WHERE") {
		return TokenType::KeywordWhere;
	} else if (upper == "AND") {
		return TokenType::KeywordAnd;
	} else {
		return TokenType::Identifier;
	}
}

std::vector<Token> tokenize(const std::string& input) {
	std::vector<Token> tokens;
	std::size_t i = 0;
	std::size_t start;
	while (i < input.size()) {
		unsigned char c = static_cast<unsigned char>(input[i]);
		if (std::isspace(c)) {
			i++;
		} else if (std::isdigit(c)) {
			start = i;
			while (i < input.size() && std::isdigit(static_cast<unsigned char>(input[i]))) {
				i++;
			}
			tokens.push_back({TokenType::Number, input.substr(start, i - start)});
		} else if (input[i] == '\'') {
			i++;
			start = i;
			while (i < input.size() && input[i] != '\'') {
				i++;
			}
			if (i == input.size()) {
				tokens.push_back({TokenType::Invalid, input.substr(start, i - start)});
			} else {
				tokens.push_back({TokenType::String, input.substr(start, i - start)});
				i++;
			}
		} else if (std::isalpha(c) || input[i] == '_') {
			start = i;
			while (i < input.size() && (std::isalnum(static_cast<unsigned char>(input[i])) || input[i] == '_')) {
				i++;
			}
			std::string word = input.substr(start, i - start);
			tokens.push_back({classify_word(word), word});
		} else {
			switch (input[i]) {
				case '*':
					tokens.push_back({TokenType::Asterisk, std::string(1, input[i])});
					break;
				case ',':
					tokens.push_back({TokenType::Comma, std::string(1, input[i])});
					break;
				case '(':
					tokens.push_back({TokenType::LParen, std::string(1, input[i])});
					break;
				case ')':
					tokens.push_back({TokenType::RParen, std::string(1, input[i])});
					break;
				case ';':
					tokens.push_back({TokenType::Semicolon, std::string(1, input[i])});
					break;
				case '=':
					tokens.push_back({TokenType::Equal, std::string(1, input[i])});
					break;
				case '<':
					tokens.push_back({TokenType::Less, std::string(1, input[i])});
					break;
				case '>':
					tokens.push_back({TokenType::Greater, std::string(1, input[i])});
					break;
				default:
					tokens.push_back({TokenType::Invalid, std::string(1, input[i])});
					break;
			}
			i++;		
		}
	}
	return tokens;
}
