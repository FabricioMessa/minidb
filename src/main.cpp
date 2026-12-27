#include "repl.hpp"

int main(int argc, char* argv[]) {
	std::string db_file = (argc >= 2) ? argv[1] : "minidb.db";
	run_repl(db_file);
	return 0;
}
