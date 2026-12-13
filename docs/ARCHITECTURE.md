# MiniDB Architecture
MiniDB uses a layered architecture inspired by SQLite, split into a Front-end (SQL compiler) and a Back-end (storage engine).

## Pipeline Diagram

```text
        User Input (stdin)
                |
                v
          +-----------+
          |   REPL    |---(starts with '.')---> Meta-commands (.exit, .help)
          +-----------+
                | (SQL query)
                v
          +-----------+
          | Tokenizer |
          +-----------+
                |
                v
		  +-----------+
          |   Parser  |
          +-----------+
                |
                v
          +-----------+
          |  Executor |
          |     &     |
          |   Cursor  |
          +-----------+
                |
                v
		  +-----------+
          |  B++ TREE |
          +-----------+
                |
                v
 	      +-----------+
          |   Pager   |
          +-----------+
                |
                v
          +-----------+
          |  Disk .db |
          +-----------+
```

## Core Components

- **REPL:** Reads user input in an interactive loop, handles meta-commands (.exit, .help), and forwards SQL queries.
- **Tokenizer:** Splits a raw SQL string into a sequence of labeled tokens.
- **Parser:** Validates the grammar of the tokens and builds a structured Statement.
- **Executor & Cursor:** Receives an already valid Statement and coordinates the operation using a Cursor.
- **B+ Tree:** Indexes and stores rows sorted by id key, using binary search to keep lookups fast.
- **Pager:** Manages the in-memory cache of raw 4096-byte pages and handles all reads/writes to the .db file on disk.

## Storage Parameters (v1)

- **Page size:** 4096 bytes
- **Initial schema:** `users(id INT, username CHAR(32), email CHAR(255))`
