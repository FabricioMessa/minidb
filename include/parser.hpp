#pragma once
#include <string>
#include <vector>
#include "row.hpp"
#include "tokenizer.hpp"
enum class StatementType {
	Insert,
	Select
};

struct Statement {
	StatementType type = StatementType::Select;
	Row row_to_insert{};
};

struct ParseResult {
	bool ok = false;
	Statement statement{};
	std::string error_message;
};

ParseResult parse_statement(const std::vector<Token>& tokens);
