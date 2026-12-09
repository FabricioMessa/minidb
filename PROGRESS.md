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
