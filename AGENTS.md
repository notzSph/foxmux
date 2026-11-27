# foxmux repository guide

## Goal and constraints
- foxmux is a C-first, suckless-style layout engine for native Firefox tabs.
- Keep the inherited X11 window manager in `zdwm.c` as historical source/reference; foxmux itself must not manage the desktop root window.
- Firefox integration must use real Firefox tab/browser elements. Never describe mocks, iframes, or separate Firefox windows as native-tab support.
- Keep `config.h` as the compile-time configuration entry point and retain the Makefile build.
- Preserve inherited copyright and license notices when adapting code.

## Implementation
- Keep layout functions and `Client`/`Monitor` concepts close to dwm where practical.
- Keep browser lifecycle/IPC separate from layout calculations. Geometry is applied through a backend callback.
- Prefer small C99 code, no framework dependencies, explicit ownership, and checked integer geometry.
- Keep the project buildable at each milestone. Mark mock functionality and Firefox limitations plainly.
- Document architectural decisions and the staged roadmap in `ARCHITECTURE.md` and `TODO.md`.

## Verification
- Build and run focused layout tests when requested by the project brief.
- Cover empty and populated layouts, geometry edge cases, tags, ordering/focus, layout changes, gaps/borders, and master sizing.
- A successful core build or mock test is not evidence of Firefox integration.
- Do not push changes or introduce destructive repository operations.
