# MiniDB — Bitácora de Progreso (`PROGRESS.md`)

## Día 1 — Miércoles 9 de diciembre de 2026
**Semana 1: Configuración y REPL**

### Qué se hizo
- Se verificó el directorio del proyecto `~/Portafolio/minidb` y se inicializó el repositorio Git en la rama `main` (`git init -b main`).
- Se creó `.gitignore` adaptado a C++ en macOS (`.DS_Store`, `build/`, `*.o`, `a.out`, `/minidb`, `*.dSYM/`, `*.db`), cuidando la diferencia entre `minidb` y `/minidb`.
- Se redactó el `README.md` inicial en inglés técnico con descripción, componentes planeados (*Planned Features*) y *Tech Stack*.
- Se verificó la autenticación SSH con `gh auth status` y se creó el repositorio público remoto en GitHub (`FabricioMessa/minidb`) con `gh repo create`.
- Primer uso de `micro`, `bat`, `eza`, `gh` y **`lazygit`** (`lg`): primer commit siguiendo *Conventional Commits* y primer `push` a `origin/main`.

### Qué quedó pendiente
- Nada pendiente del Día 1. ¡Al día con el calendario!
- **Próxima sesión (Día 2 — Jueves 10 de diciembre):** crear estructura de carpetas (`include/`, `src/`, `tests/`, `docs/`), escribir el `Makefile` (`build`, `run`, `test`, `clean`) con flags de C++20 y sanitizers (`-fsanitize=address,undefined`), compilar un programa `"hola"` inicial y probar `watchexec` en un split de Ghostty.

### Dudas abiertas / Notas de repaso
- Recordar siempre en Unix/macOS: los ejecutables no usan `.exe` (formato Mach-O + permiso `x`).
- `*.dSYM/` en macOS: guarda los **símbolos de depuración** (*debug symbols* DWARF: nombres de funciones, variables y líneas) generados al compilar con `-g` para `lldb` / sanitizers.
- Atajo clave en `lazygit`: **`p` minúscula = `git pull`**, **`P` mayúscula = `git push`** (el diálogo de `origin main` solo sale en el primer push para fijar el *upstream*).
- Tamaños de página en motores de BD y SO: siempre potencias de 2 (`4096` bytes = $2^{12}$ bytes).
- Vocabulario técnico en inglés practicado: *database engine*, *from scratch*, *debug symbols*, *on-disk*.

---

## Día 2 — Jueves 10 de diciembre de 2026
**Semana 1: Configuración y REPL**

### Qué se hizo
- Se creó la estructura de carpetas del proyecto (`include/`, `src/`, `tests/`, `docs/`) y se comprobó cómo Git solo rastrea archivos, no carpetas vacías.
- Se escribió el primer `src/main.cpp` en C++20 limpio (`std::cout`, sin `<bits/stdc++.h>` ni `using namespace std;`).
- Se construyó desde cero el `Makefile` con targets `build`, `run`, `test` y `clean`, usando `clang++`, `-std=c++20`, warnings estrictos (`-Wall -Wextra -Wpedantic`), símbolos DWARF (`-g`) y sanitizers (`-fsanitize=address,undefined`).
- Se diagnosticaron y resolvieron errores reales del linker `ld` (`Undefined symbols: "_main"`, `open() failed errno=2`) y reglas de dependencias vs. comandos con `Tab` en GNU Make.
- Se configuró `Victor Mono` en Ghostty (usando `ghostty +list-fonts | rg -i victor`), se instaló `watchexec` con Homebrew y se probó el flujo a dos paneles con splits de Ghostty (`Cmd+D`, `Cmd+Option+flechas`) recompilando automáticamente al guardar en `micro`.

### Qué quedó pendiente
- Nada pendiente del Día 2. ¡Al día con el calendario!
- **Próxima sesión (Día 3 — Viernes 11 de diciembre):** construir el **REPL** interactivo (`minidb> `), lectura de líneas con `std::getline`, manejo limpio de `EOF` (`Ctrl+D`), meta-comandos `.exit` y `.help`, y mensaje claro ante comandos desconocidos.

### Dudas abiertas / Notas de repaso
- En un `Makefile`: en la misma línea después de `:` van solo **dependencias** (archivos o reglas); debajo con **1 `Tab`** van los **comandos de shell**.
- `.PHONY` es indispensable cuando un target de acción (como `build`) coincide con el nombre de una carpeta real en disco (`build/`).
- `watchexec -e cpp,hpp -- make`: el filtro `-e cpp,hpp` evita bucles infinitos cuando el compilador escribe binarios dentro de `build/`.
- Sanitizers en RAM: **ASan (`address`)** atrapa accesos fuera de límites (*buffer overflow*, *use-after-free*); **UBSan (`undefined`)** atrapa *Undefined Behavior* de C++ (overflow de `int`, `nullptr`, desalineación).

---

## Día 3 — Viernes 11 de diciembre de 2026
**Semana 1: Configuración y REPL**

### Qué se hizo
- Se separó la arquitectura inicial en cabecera [`include/repl.hpp`](file:///Users/fmessa/Portafolio/minidb/include/repl.hpp) (`#pragma once`) e implementación [`src/repl.cpp`](file:///Users/fmessa/Portafolio/minidb/src/repl.cpp), manteniendo [`src/main.cpp`](file:///Users/fmessa/Portafolio/minidb/src/main.cpp) limpio como punto de entrada.
- Se implementó el bucle **REPL** interactivo con prompt `minidb> ` y lectura completa de líneas mediante `std::getline(std::cin, line)` (soportando espacios intermedios).
- Se implementó manejo limpio de **`EOF`** (`Ctrl+D` / fin de tubería `stdin`) verificando `!std::getline(...)` para evitar bucles infinitos.
- Se escribió una función auxiliar `static std::string trim(...)` (*internal linkage*) usando `find_first_not_of`, `find_last_not_of` y `substr(first, last - first + 1)`.
- Se separó la ruta de **meta-comandos** (`line.starts_with(".")`: `.exit`, `.help`, y `Unrecognized command`) de la ruta de futuras **sentencias SQL** (`Unrecognized statement`), usando `<<` sin asignaciones temporales en el *heap*.
- Se practicó flujo multi-panel en Ghostty (5 splits simultáneos: 3 editores `micro`, `watchexec` arriba a la derecha y ejecución interactiva abajo a la derecha con `Cmd+Shift+D`).

### Qué quedó pendiente
- Nada pendiente del Día 3. ¡Al día con el calendario!
- **Próxima sesión (Día 4 — Sábado 12 de diciembre):** sesión de teoría y diseño de arquitectura de SQLite/MiniDB (*tokenizer → parser → execution → B+ tree → pager → disk*), redactar `docs/ARCHITECTURE.md` con diagrama propio en ASCII y crear la primera rama de trabajo en Git para la Semana 2.

### Dudas abiertas / Notas de repaso
- `std::getline(std::cin, line)` vs `std::cin >> word`: `>>` corta en el primer espacio; `getline` lee toda la línea y se evalúa como `false` al recibir `EOF`.
- `static` a nivel de archivo en C++ (*internal linkage*): evita colisiones de símbolos en el linker `ld` cuando dos `.cpp` tienen funciones auxiliares con el mismo nombre.
- Evitar `+` dentro de `std::cout`: encadenar con `<<` evita alojar `std::string` temporales en memoria dinámica.

---

## Día 4 — Sábado 12 de diciembre de 2026
**Semana 1: Configuración y REPL**

### Qué se hizo
- Se estudió la arquitectura en capas de SQLite / MiniDB dividida en **Front-end** (compilador SQL: REPL, Tokenizer, Parser) y **Back-end** (motor de almacenamiento: Executor & Cursor, B+ Tree, Pager de 4096 bytes, Disco).
- Se clarificaron las fronteras de abstracción entre capas (por qué el Parser atrapa errores gramaticales antes del Executor, por qué el B+ Tree detecta claves duplicadas y por qué el Pager actúa como caché ciega de bloques crudos de 4096 bytes).
- Se redactó [`docs/ARCHITECTURE.md`](file:///Users/fmessa/Portafolio/minidb/docs/ARCHITECTURE.md) en inglés técnico con diagrama de pipeline propio en ASCII, responsabilidades de cada componente y parámetros iniciales de almacenamiento (`v1`).
- Creación de la primera rama de trabajo (`feat/parser-and-table`) desde `lazygit` para aislar el desarrollo de la Semana 2 respecto a `main`.

### Qué quedó pendiente
- ¡**Semana 1 completada al 100 % y en fecha**!
- **Mañana (Día 5 — Domingo 13 de diciembre):** descanso o repaso ligero (mini-quiz global de la Semana 1).
- **Lunes 14 de diciembre (inicio de Semana 2):** implementar el **Tokenizer** SQL (palabras clave, identificadores, números, strings, símbolos) sobre la rama `feat/parser-and-table`.

### Dudas abiertas / Notas de repaso
- Fronteras de responsabilidad:
  - **Tokenizer:** string crudo → secuencia de `Token`.
  - **Parser:** valida gramática de `Token`s → `Statement` (detiene errores de sintaxis).
  - **B+ Tree:** único dueño del orden y búsqueda por clave `id` (detecta `Duplicate Key`).
  - **Pager:** caché en RAM de páginas crudas de 4096 bytes + I/O a disco (no conoce filas ni `id`s).
- En diagramas ASCII dentro de Markdown: usar siempre espacios (nunca `Tab`) porque GitHub renderiza cada `Tab` como 8 columnas.

---

## Día 6 — Lunes 14 de diciembre de 2026
**Semana 2: Parser y tabla en memoria** *(rama `feat/parser-and-table`)*

### Qué se hizo
- Se diseñó [`include/tokenizer.hpp`](file:///Users/fmessa/Portafolio/minidb/include/tokenizer.hpp) con `enum class TokenType` (7 palabras clave SQL, `Identifier`, `Number`, `String`, 8 símbolos/operadores e `Invalid`), `struct Token` (`type`, `lexeme`) y la firma `tokenize(const std::string& input)`.
- Se implementó el escáner léxico completo en [`src/tokenizer.cpp`](file:///Users/fmessa/Portafolio/minidb/src/tokenizer.cpp):
  - Salto de espacios en blanco (`std::isspace`).
  - Números enteros (`std::isdigit`) con patrón de intervalo semiabierto `[start, i)`.
  - Strings SQL entre comillas simples (`'...'`) extrayendo el contenido limpio sin comillas y detectando comillas sin cerrar (`TokenType::Invalid`) sin desbordar memoria.
  - Función `static TokenType classify_word(...)` insensible a mayúsculas/minúsculas para distinguir las 7 *keywords* SQL (`SELECT`, `INSERT`, `INTO`, `VALUES`, `FROM`, `WHERE`, `AND`) de identificadores (`users`, `id`, etc.).
  - `switch` con `break;` explícito para los 8 símbolos (`*`, `,`, `(`, `)`, `;`, `=`, `<`, `>`) y `default` hacia `TokenType::Invalid`.
  - Conversión segura `static_cast<unsigned char>` antes de invocar `<cctype>` para evitar *Undefined Behavior*.
- Se integró temporalmente `tokenize(line)` en [`src/repl.cpp`](file:///Users/fmessa/Portafolio/minidb/src/repl.cpp) y se verificó en vivo con sentencias `INSERT INTO users VALUES (...)`.

### Qué quedó pendiente
- Nada pendiente del Lunes 14 dic. ¡100 % al día con el calendario!
- **Próxima sesión (Martes 15 de diciembre):** escribir la suite de pruebas unitarias del Tokenizer con **GoogleTest** en `tests/` e integrar `make test` en el `Makefile`.
- Recordatorio menor antes del merge del domingo: corregir los 3 `Tab` y `B++ TREE` → `B+ Tree` en [`docs/ARCHITECTURE.md`](file:///Users/fmessa/Portafolio/minidb/docs/ARCHITECTURE.md#L33).

### Dudas abiertas / Notas de repaso
- En un lexer: después de un `while` interno que consume dígitos o letras, `i` ya apunta al siguiente carácter (ej. `,` o `)`), por lo que **no** se debe hacer un `i++` adicional; en cambio, en un string `'...'` sí se hace un `i++` extra para saltar la comilla de cierre.
- En C++, todo `case` de un `switch` necesita `break;` (o `return`) para evitar *fallthrough* accidental hacia los casos siguientes.
- Las funciones de `<cctype>` requieren `static_cast<unsigned char>(ch)` para no caer en *Undefined Behavior* con caracteres fuera de ASCII básico.

---

## Jueves 17 de diciembre de 2026 *(reajuste de Semana 2 tras pausa mar 15 / mié 16)*
**Semana 2: Parser y tabla en memoria** *(rama `feat/parser-and-table`)*

### Qué se hizo
- Se reajustó el calendario de los 4 días restantes de la Semana 2 (Jue 17 → Dom 20 dic) para absorber los 2 días sin afectar la Semana 3 (Pager) ni las Semanas 4–5 (B+ Tree).
- Se integró **GoogleTest** (`/opt/homebrew/opt/googletest`) en [`Makefile`](file:///Users/fmessa/Portafolio/minidb/Makefile) bajo el target `make test`:
  - Uso de `$(filter-out src/main.cpp, $(SRCS))` para evitar colisión de símbolo duplicado `_main` contra `-lgtest_main` en el linker `ld`.
  - Uso de `-isystem` para cabeceras externas y compilación con ASan + UBSan activos.
- Se escribió la suite completa de pruebas unitarias [`tests/test_tokenizer.cpp`](file:///Users/fmessa/Portafolio/minidb/tests/test_tokenizer.cpp) (6 tests cubriendo entradas vacías/espacios, `SELECT`, `INSERT` con números y strings sin comillas, keywords *case-insensitive* vs. identificadores con prefijos similares como `selected`, strings sin cerrar y símbolos desconocidos).
- Flujo TDD en vivo con `watchexec -e cpp,hpp -- make test` (`[  PASSED  ] 6 tests.` en 0 ms).

### Qué quedó pendiente (plan reajustado Semana 2)
- **Mañana (Viernes 18 de diciembre):** esquema fijo **`Row`** (`include/row.hpp`, `src/row.cpp`) con serialización/deserialización a bytes (`memcpy`, offsets, 291 bytes) + **Parser** de `INSERT` y `SELECT` → `Statement` con errores claros + sus tests en GoogleTest.
- **Sábado 19 de diciembre:** tabla en memoria en páginas de 4096 bytes (`Table`, error de tabla llena) + conectar `INSERT` y `SELECT` de punta a punta en el REPL.
- **Domingo 20 de diciembre (~1 h):** script de test de integración alimentando comandos al REPL + mini-quiz semanal + merge de `feat/parser-and-table` a `main` con `lazygit`.
- Recordatorio menor antes del merge: corregir los 3 `Tab` y `B++ TREE` → `B+ Tree` en [`docs/ARCHITECTURE.md`](file:///Users/fmessa/Portafolio/minidb/docs/ARCHITECTURE.md#L33).

### Dudas abiertas / Notas de repaso
- `ASSERT_EQ` vs `EXPECT_EQ` en GoogleTest: `ASSERT_EQ` aborta el test actual si falla (obligatorio al validar `.size()` antes de indexar `tokens[i]`); `EXPECT_EQ` reporta el fallo y continúa evaluando el resto del test.
- En pruebas unitarias por capas: el Tokenizer solo valida formación léxica de tokens; el orden gramatical (`users SELECT *`) es responsabilidad de los tests del Parser.

---

## Viernes 18 de diciembre de 2026
**Semana 2: Parser y tabla en memoria** *(rama `feat/parser-and-table`)*

### Qué se hizo
- **Bloque 1 completado al 100 % (`Row` + serialización binaria):**
  - Se creó [`include/row.hpp`](file:///Users/fmessa/Portafolio/minidb/include/row.hpp) con constantes `inline constexpr` para tamaños y offsets sin números mágicos (`ROW_SIZE = 291` bytes: `id` 4B + `username` 32B + `email` 255B) y `struct Row`.
  - Se implementó [`src/row.cpp`](file:///Users/fmessa/Portafolio/minidb/src/row.cpp) con `serialize_row` (`std::memset` a cero + `std::memcpy`) y `deserialize_row` (lectura segura con `strnlen` evitando desbordamiento cuando un campo ocupa los 32 o 255 bytes exactos sin `'\0'`).
  - Se escribió [`tests/test_row.cpp`](file:///Users/fmessa/Portafolio/minidb/tests/test_row.cpp) con pruebas *round-trip* básicas y de longitud máxima (`[  PASSED  ] 8 tests.` bajo ASan + UBSan).
- **Bloque 2 completado al 100 % (`Parser`):**
  - Se definió [`include/parser.hpp`](file:///Users/fmessa/Portafolio/minidb/include/parser.hpp) (`StatementType`, `Statement`, `ParseResult`, `parse_statement`).
  - Se implementó [`src/parser.cpp`](file:///Users/fmessa/Portafolio/minidb/src/parser.cpp) con validaciones gramaticales completas para `SELECT * FROM users [;]` e `INSERT INTO users VALUES (id, 'user', 'email') [;]`, verificación de límites de columna (`USERNAME_SIZE`, `EMAIL_SIZE`), conversión segura de `id` con `std::stoul` y mensajes de error claros.
  - Se escribió [`tests/test_parser.cpp`](file:///Users/fmessa/Portafolio/minidb/tests/test_parser.cpp) (que detectó en vivo un bug `!=` vs `==` en `KeywordInsert`), alcanzando **`[  PASSED  ] 12 tests.` en 3 suites** (1 ms, ASan + UBSan limpios).

### Qué quedó pendiente (plan reajustado Semana 2)
- ¡Nada pendiente del Viernes 18 dic!
- **Mañana (Sábado 19 de diciembre):** tabla en memoria en páginas de 4096 bytes (`Table`, error de tabla llena) + conectar `INSERT` y `SELECT` funcionando de punta a punta en el REPL.
- **Domingo 20 de diciembre (~1 h):** script de test de integración del REPL + mini-quiz semanal + merge de `feat/parser-and-table` a `main` con `lazygit`.

### Dudas abiertas / Notas de repaso
- Por qué no hacer `memcpy` de un `struct` con `std::string` directo a disco: `std::string` almacena punteros a direcciones efímeras del *heap*, no los caracteres en línea.
- `strnlen(ptr, MAX_SIZE)` protege contra lecturas fuera de rango cuando una columna `CHAR(N)` llena sus `N` bytes sin dejar terminador nulo `'\0'`.
- El linker (`ld`) actúa solo al compilar; los accesos fuera de rango a un `std::vector` al correr los atrapa **AddressSanitizer (ASan)**.

---

## Lunes 21 de diciembre de 2026 *(Súper-sesión 3 en 1: Sáb 19 + Dom 20 + Lun 21 dic)*
**Cierre de Semana 2 + Inicio de Semana 3: Persistencia en disco**

### Qué se hizo
- **Fase 1 (Sáb 19 dic) — Tabla en memoria paginada + ejecución de punta a punta:**
  - Se instaló y configuró **Helix (`hx`)** con `clangd` (LSP), tema `nord`, forma de cursor por modo y `compile_flags.txt` (regla IWYU).
  - Se creó [`include/table.hpp`](file:///Users/fmessa/Portafolio/minidb/include/table.hpp) y [`src/table.cpp`](file:///Users/fmessa/Portafolio/minidb/src/table.cpp) con páginas de 4096 bytes asignadas bajo demanda usando RAII (`std::unique_ptr<std::uint8_t[]>`), `row_slot` (`page_num = row_num / 14`, `byte_offset = (row_num % 14) * 291`), `execute_insert` con control `ExecuteResult::TableFull` (1400 filas max), `select_all_rows` y `execute_statement`.
  - Se escribieron pruebas unitarias en [`tests/test_table.cpp`](file:///Users/fmessa/Portafolio/minidb/tests/test_table.cpp) (cruce de páginas + límite de tabla llena), logrando **`[  PASSED  ] 14 tests.` en 4 suites** con `watchexec -r -e cpp,hpp -- make test`.
  - Se conectó el pipeline completo en [`src/repl.cpp`](file:///Users/fmessa/Portafolio/minidb/src/repl.cpp) (`REPL → Tokenizer → Parser → Executor → Table`) y se probaron `INSERT`, `SELECT` y errores de sintaxis en vivo.
- **Fase 2 (Dom 20 dic) — Integración y cierre de Semana 2:**
  - Se creó el script ejecutable [`tests/integration_test.sh`](file:///Users/fmessa/Portafolio/minidb/tests/integration_test.sh) (`chmod +x`, `set -e`, heredoc `<< 'EOF'`, verificación con `rg -q`) que valida el binario `./build/minidb` de punta a punta (`Integration test PASSED!`).
  - Merge de `feat/parser-and-table` a `main` mediante `lazygit` (`M`) y creación de la rama `feat/disk-pager` para la Semana 3.
- **Fase 3 (Lun 21 dic) — Teoría de páginas y Pager:**
  - Por qué 4096 bytes (alineación con páginas de SO y bloques de SSD/FS, localidad espacial de 14 filas por lectura), *demand paging* (*cache hit* vs. *cache miss* con `open`, `lseek`, `read`, `write`, `close`).

### Qué quedó pendiente
- **¡100 % AL DÍA CON EL CALENDARIO ORIGINAL!** Semana 2 cerrada y fusionada en `main`; teoría de Semana 3 lista.
- **Próxima sesión (Martes 22 de diciembre):** implementar el **`Pager`** (`include/pager.hpp`, `src/pager.cpp`) abriendo el archivo `.db` y cargando páginas de 4096 bytes bajo demanda en caché.

### Dudas abiertas / Notas de repaso
- `std::uint8_t` solo representa `0..255` (8 bits); usarlo como contador de bucle hasta `1400` causa *wrap-around* y bucle infinito.
- `watchexec -r`: el flag `-r` (*restart*) mata automáticamente un proceso anterior colgado si guardas un cambio nuevo.
- En `lazygit`: cambiar de rama con `Espacio` (panel `3`), fusionar otra rama en la actual con **`M`** (mayúscula).

---

## Sábado 26 de diciembre de 2026 *(Cierre completo de Semana 3: Mar 22 + Mié 23 + Sáb 26 dic; Jue 24 y Vie 25 fueron días libres)*
**Semana 3: Persistencia en disco** *(rama `feat/disk-pager` → merge a `main`)*

### Qué se hizo
- **Bloque 1 (Pager y persistencia en disco):**
  - Se creó [`include/pager.hpp`](file:///Users/fmessa/Portafolio/minidb/include/pager.hpp) y [`src/pager.cpp`](file:///Users/fmessa/Portafolio/minidb/src/pager.cpp) con RAII (`~Pager()` cierra `file_descriptor`, copias deshabilitadas), syscalls POSIX (`::open`, `::lseek`, `::read`, `::write`, `::close`), caché de páginas bajo demanda (`get_page`) y volcado a disco (`flush`).
  - Se conectó `Pager` dentro de `Table` (`Table(filename)`, `~Table()` → `close()` haciendo *flush* de páginas llenas y de la última página parcial), y se habilitó argumento CLI `./build/minidb <archivo.db>` en [`src/main.cpp`](file:///Users/fmessa/Portafolio/minidb/src/main.cpp) y [`src/repl.cpp`](file:///Users/fmessa/Portafolio/minidb/src/repl.cpp).
  - Se verificó en vivo la persistencia tras reiniciar `./build/minidb demo.db` y se inspeccionó el archivo binario con **`xxd`** (observando `id = 42` como `2a00 0000` en *Little-Endian*, `fabricio` en `0x04` y `fab@ucsp.pe` en `0x24`).
- **Bloque 2 (Abstracción `Cursor` y Refactor):**
  - Se creó [`include/cursor.hpp`](file:///Users/fmessa/Portafolio/minidb/include/cursor.hpp) y [`src/cursor.cpp`](file:///Users/fmessa/Portafolio/minidb/src/cursor.cpp) (`table_start`, `table_end`, `cursor_value`, `cursor_advance`).
  - Se refactorizó [`src/table.cpp`](file:///Users/fmessa/Portafolio/minidb/src/table.cpp) (`execute_insert` y `select_all_rows`) para operar a través de `Cursor`, preparando la interfaz exacta para el B+ Tree.
- **Bloque 3 (Pruebas y cierre de Semana 3):**
  - Se agregaron pruebas unitarias de persistencia tras reinicio (`PersistsRowsAcrossRestart`) y de `Cursor` (`CursorHandlesEmptyAndAdvance`) en [`tests/test_table.cpp`](file:///Users/fmessa/Portafolio/minidb/tests/test_table.cpp), alcanzando **`[  PASSED  ] 16 tests.` en 4 suites** (2 ms, ASan + UBSan limpios).
  - Se actualizó [`tests/integration_test.sh`](file:///Users/fmessa/Portafolio/minidb/tests/integration_test.sh) para ejecutarse sobre un archivo `.db` limpio en `/tmp`.

### Qué quedó pendiente
- **¡SEMANA 3 COMPLETADA AL 100 % Y PUNTUAL EN EL CALENDARIO!**
- **Mañana (Domingo 27 de diciembre):** descanso / repaso ligero.
- **Lunes 28 de diciembre (inicio de Semana 4 — B+ Tree parte 1):** teoría de B-tree vs. B+ tree, diseño del formato binario de nodo hoja dentro de una página de 4096 bytes (cabecera + celdas) sobre la rama `feat/bplus-tree`.

### Dudas abiertas / Notas de repaso
- *Variable shadowing* en C++: escribir `int file_descriptor = ...` dentro de un constructor oculta el atributo `this->file_descriptor` y lo deja en `-1`.
- En POSIX, `open`/`lseek`/`read`/`write` devuelven `-1` en caso de error.
- Arquitectura *Little-Endian* en Apple Silicon (ARM64): un `uint32_t` con valor `42` (`0x0000002a`) se guarda en disco como `2a 00 00 00`.
- `Cursor` desacopla al Executor de la estructura física subyacente (tabla plana hoy, hojas enlazadas de B+ Tree la próxima semana).

---

## Lunes 28 de diciembre de 2026
**Semana 4: B+ Tree (parte 1)** *(rama `feat/bplus-tree`)*

### Qué se hizo
- Se estudió la teoría de **B-Tree vs. B+ Tree** (factor de ramificación $B$ en páginas de 4096 bytes vs. árboles binarios AVL/RB, nodos internos con solo claves y punteros a hijos, hojas enlazadas con `next_leaf` para consultas de rango rápidas).
- Se diseñó el formato binario exacto de página para ambos tipos de nodo:
  - Cabecera común de 6 bytes (`node_type`, `is_root`, `parent_pointer`).
  - Nodo Hoja: cabecera de 14 bytes (`+ num_cells`, `next_leaf`), celdas de 295 bytes (`key` 4B + `Row` 291B), `LEAF_NODE_MAX_CELLS = 13`, constantes de split (`7` y `7`).
  - Nodo Interno: cabecera de 14 bytes (`+ num_keys`, `right_child`), celdas de 8 bytes (`child` 4B + `key` 4B), `INTERNAL_NODE_MAX_CELLS = 510`.
- Se creó [`include/btree.hpp`](file:///Users/fmessa/Portafolio/minidb/include/btree.hpp) con todas las constantes `inline constexpr` y `static_assert` en tiempo de compilación, y [`tests/test_btree.cpp`](file:///Users/fmessa/Portafolio/minidb/tests/test_btree.cpp) (`[  PASSED  ] 17 tests.` en 5 suites, 2 ms).

### Qué quedó pendiente
- Nada pendiente del Lunes 28 dic. ¡100 % al día con el calendario original!
- **Próxima sesión (Martes 29 de diciembre):** implementar las funciones de acceso por offsets del **Nodo Hoja** (`src/btree.cpp`) y la **inserción ordenada con búsqueda binaria**.

### Dudas abiertas / Notas de repaso
- En un B+ Tree, cada hoja guarda un rango distinto de claves ordenadas y se enlaza a la siguiente mediante `next_leaf` (permitiendo recorridos de rango en tiempo lineal sin volver a la raíz).
- En un nodo interno, $K$ claves separan $K + 1$ hijos, por eso existe el campo `right_child` en la cabecera interna.
- `enum class NodeType : std::uint8_t` fija el tamaño del enum en exactamente 1 byte; `static_assert` valida el layout en tiempo de compilación.
