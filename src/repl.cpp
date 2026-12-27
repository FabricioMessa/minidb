#include "repl.hpp"
#include "tokenizer.hpp"
#include <iostream>
#include <string>
#include <vector>
#include "parser.hpp"
#include "table.hpp"

static std::string trim(const std::string& str) {
	std::size_t first = str.find_first_not_of(" \t\r\n");
	if (first == std::string::npos) {
		return "";
	}
	std::size_t last = str.find_last_not_of(" \t\r\n");
	return str.substr(first, last - first + 1);
}

void run_repl(const std::string& db_filename) {
	Table table(db_filename);
	while(true) {
		std::cout << "minidb> ";
		std::string line;
		if (!std::getline(std::cin, line)) {
			std::cout << "\n";
			break;
		}
		line = trim(line);
		if (line.empty()) {
			continue;
		} else if (line.starts_with(".")) {
			if (line == ".exit") {
				break;
			} else if (line == ".help") {
				std::cout << ".help -> Shows available commands.\n";
				std::cout << ".exit -> Exit MiniDB.\n";
			} else {
				std::cout << "Unrecognized command: " << line << "\n";
			}
		} else {
			std::vector<Token> tokens = tokenize(line);
			ParseResult parsed = parse_statement(tokens);
			if (!parsed.ok) {
				std::cout << parsed.error_message << '\n';
				continue;
			}
			ExecuteResult result = execute_statement(parsed.statement, table);
			if (result == ExecuteResult::Success) {
				std::cout << "Executed.\n";
			} else {
				std::cout << "Error: Table full.\n";
			}
		}
	}
}
