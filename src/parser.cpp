#include "parser.hpp"

static ParseResult make_error(const std::string& msg) {
    ParseResult res;
    res.ok = false;
    res.error_message = msg;
    return res;
}

static ParseResult parse_select(const std::vector<Token>& tokens) {
    bool valid_size = (tokens.size() == 4) || (tokens.size() == 5 && tokens[4].type == TokenType::Semicolon);

    if (!valid_size) {
        return make_error("Syntax error: invalid SELECT.");
    }
    
    if (tokens[1].type != TokenType::Asterisk) {
        return make_error("Syntax error: expected '*' after SELECT.");
    }

    if (tokens[2].type != TokenType::KeywordFrom) {
        return make_error("Syntax error: expected FROM.");
    } else if (tokens[3].type != TokenType::Identifier) {
        return make_error("Syntax error: expected table name.");
    } else if (tokens[3].lexeme != "users") {
        return make_error("Error: unknown table	");
    }
    
    ParseResult res;
    res.ok = true;
    res.statement.type = StatementType::Select;
    return res;
}

static ParseResult parse_insert(const std::vector<Token>& tokens) {
    bool valid_size = (tokens.size() == 11) ||
                      (tokens.size() == 12 && tokens[11].type == TokenType::Semicolon);
    if (!valid_size) {
        return make_error("Syntax error: invalid INSERT.");
    }
    if (tokens[1].type != TokenType::KeywordInto ||
        tokens[2].type != TokenType::Identifier ||
        tokens[3].type != TokenType::KeywordValues ||
        tokens[4].type != TokenType::LParen ||
        tokens[6].type != TokenType::Comma ||
        tokens[8].type != TokenType::Comma ||
        tokens[10].type != TokenType::RParen) {
        return make_error("Syntax error: malformed INSERT.");
    }
    if (tokens[2].lexeme != "users") {
        return make_error("Error: unknown table.");
    }

    if (tokens[5].type != TokenType::Number || tokens[5].lexeme.size() > 9) {
        return make_error("Error: invalid id.");
    }
    if (tokens[7].type != TokenType::String || tokens[7].lexeme.size() > USERNAME_SIZE) {
        return make_error("Error: invalid username.");
    }
    if (tokens[9].type != TokenType::String || tokens[9].lexeme.size() > EMAIL_SIZE) {
        return make_error("Error: invalid email.");
    }

    ParseResult res;
    res.ok = true;
    res.statement.type = StatementType::Insert;
    res.statement.row_to_insert.id = static_cast<std::uint32_t>(std::stoul(tokens[5].lexeme));
    res.statement.row_to_insert.username = tokens[7].lexeme;
    res.statement.row_to_insert.email = tokens[9].lexeme;
    return res;
}

ParseResult parse_statement(const std::vector<Token>& tokens) {
    if (tokens.empty()) {
        return make_error("Syntax error: empty statement.");
    }
    for (const Token& token : tokens) {
        if (token.type == TokenType::Invalid) {
            return make_error("Syntax error: invalid token.");
        }
    }

	if (tokens[0].type == TokenType::KeywordSelect) {
	    return parse_select(tokens);
	} else if (tokens[0].type == TokenType::KeywordInsert) {
	    return parse_insert(tokens);
	} else {
	    return make_error("Syntax error: unrecognized statement.");
	}
}
