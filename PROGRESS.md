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
