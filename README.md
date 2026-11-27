# foxmux

foxmux is an experimental C layout engine intended to tile native Firefox tabs within one Firefox window. This milestone extracts the state and geometry layer from the inherited zdwm 6.6 source snapshot.

## Current status

The C library implements master/stack, floating, monocle, three-column, and horizontal-grid geometry, client ordering, focus, tags, master sizing, and a browser-backend geometry callback. Its tests use an in-process mock. Firefox integration is **not implemented**. The mock is not a Firefox demonstration.

Mozilla's current Firefox source documentation describes privileged `gBrowser` tab/browser controls and a native Split View that displays two tabs. The required four-tab concurrent layout is not yet established. See [ARCHITECTURE.md](ARCHITECTURE.md) for feasibility and design limits, and [TODO.md](TODO.md) for next phases.

`firefox-poc.js` is an unvalidated Browser Console experiment that attempts to place four real Firefox tabs in one native Split View and reports how many Firefox says are active. It must be run manually in a disposable Firefox window with the Browser Console. Its result is not a passing integration test, and it may be rejected or render only the two panels Firefox supports.

## Build

```sh
make
make test
```

`make` builds `libfoxmux.a`, a backend-neutral static C library. `config.def.h` is copied to `config.h` and provides compile-time defaults. The inherited desktop manager sources and its previous configuration are retained as `zdwm.c`, `drw.*`, `zdwm.config.def.h`, and `zdwm.1`; foxmux does not claim to run or manage the X11 desktop.

## Backend contract

Initialize a `Monitor` with the available browser content rectangle and a `FoxmuxBackend`. Attach caller-owned `Client` records with stable tab IDs, choose a layout, and call `foxmux_arrange` when state or viewport changes. The backend's `resize` callback receives the content rectangle and border size; its focus callback receives the selected tab ID. The backend is responsible for all tab discovery, native tab lifecycle, browser input/rendering, and transport.

## License

See [LICENSE](LICENSE). Adapted source retains the original notice.
