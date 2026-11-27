# foxmux roadmap

## Phase 0 — Audit and feasibility
- [x] Inventory inherited X11 code, layout dependencies, configuration, and build.
- [x] Record Firefox native tab and Split View findings.
- [x] Separate documented facts from unverified integration assumptions.

## Phase 1 — C layout foundation
- [x] Extract backend-neutral client/monitor/layout types and geometry callback.
- [x] Preserve tile, monocle, three-column, and horizontal-grid layout entry points.
- [x] Add client ordering, focus, visibility/tag, and layout dispatch primitives.
- [x] Add a mock backend and regression coverage for geometry and state operations.
- [x] Preserve the floating layout's existing-geometry behavior.
- [ ] Add user-driven floating placement/resizing and persistent profile-specific state.

## Phase 2 — Firefox proof of concept
- [ ] Identify a supported way to load privileged browser-chrome integration.
- [ ] Mount four actual native tab browsers concurrently in one top-level Firefox window.
- [ ] Validate input, focus, scrolling, navigation, process isolation, resize, lifecycle, and authenticated pages.
- [ ] Report exact unsupported cases if Gecko prevents the target.

## Phase 3 — Integrate C and Firefox
- [ ] Choose and implement transport after the privileged bridge mechanism is verified.
- [ ] Synchronize tab lifecycle, focus, geometry, layout, and viewport updates.
- [ ] Exercise inherited layouts against real Firefox tabs.

## Phase 4 — User integration
- [ ] Add profile-aware launch commands and state.
- [ ] Document stable WM_CLASS / outer-WM matching behavior.
- [ ] Select key bindings after accounting for Firefox and zdwm shortcuts.
