#!/usr/bin/env zsh
set -e

make build > /dev/null

rm -f /tmp/minidb_int.db
OUTPUT=$(./build/minidb /tmp/minidb_int.db << 'EOF'
INSERT INTO users VALUES (1, 'fabricio', 'fab@ucsp.pe');
INSERT INTO users VALUES (2, 'ada', 'ada@lovelace.dev');
SELECT * FROM users;
SELECT * FORM users;
.exit
EOF
)

echo "$OUTPUT" | rg -q '\(1, fabricio, fab@ucsp\.pe\)'
echo "$OUTPUT" | rg -q '\(2, ada, ada@lovelace\.dev\)'
echo "$OUTPUT" | rg -q 'Syntax error: expected FROM\.'

echo "Integration test PASSED!"
