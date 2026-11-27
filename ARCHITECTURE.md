# foxmux architecture and feasibility

## Repository audit

This checkout is a source snapshot of zdwm 6.6. The desktop manager in `zdwm.c` combines X11 event handling, EWMH/ICCCM behavior, bars, key input, monitor discovery, and layout functions. `tile`, `monocle`, and `nexttiled` are self-contained in terms of layout policy but call the X11-bound resize path. `tcl.c` and `horizgrid.c` depend on `Monitor`, `Client`, `nexttiled`, `resize`, and dwm geometry macros. `movestack.c` depends on `selmon`, visibility and arrange globals; `shiftview.c` depends on tag configuration and `view`. `drw.*`, bar/event management, Xinerama, and root-window ownership are desktop-WM concerns and are not part of the browser layout core.

The original `config.def.h` sets `mfact`, `nmaster`, border size, gaps, layout list, Firefox launch commands, and zdwm key bindings/rules. The legacy source reads border size but does not currently implement the configured `gappx`; foxmux implements a content-area gap in its own backend-neutral geometry path. The original X11 application remains as `zdwm.c` during extraction so inherited functionality is not prematurely lost.

## Firefox feasibility (checked 2026-11-27)

Installed Firefox reports version 157.0. Mozilla's current Firefox Source Docs state that `gBrowser` owns a `<xul:browser>` per tab, and document privileged APIs including `addTabSplitView`, `splitViewBrowsers`, and `showSplitViewPanels`. Current Firefox Split View is explicitly described as “Two tabs side by side”; the documented interface is browser-chrome-level, not a normal WebExtension API. This supports exploring a privileged browser-chrome integration for two real tabs, but it does not establish four-way tiling or a supported arbitrary-N API.

Ordinary WebExtensions cannot access privileged browser chrome or reposition the native tab browser elements. Mozilla's WebExtensions guidance says Split View displays two tabs and notes that APIs for extensions to create/remove split views are being developed. A native-messaging host alone also cannot manipulate `gBrowser`; it would need a privileged browser-side component or add-on bridge. Firefox's privileged APIs are internal browser-chrome interfaces, not a stable third-party embedding contract. A privileged bridge could use a Unix-domain socket via a native host, or native messaging over stdio, but the browser-side privilege/loading mechanism and compatibility policy must be proven before choosing one. `firefox-poc.js` probes the privileged two/four-tab path manually but has not been executed in this workspace. No working browser integration is claimed in this milestone.

## Design decisions

- `foxmux.h` defines browser-independent `Client`, `Monitor`, and `Layout` types.
- `foxmux.c` owns layout calculations, client list/focus/order/tag primitives, and dispatches geometry through `FoxmuxBackend.resize`.
- `tile`, floating, `monocle`, `tcl`, and `horizgrid` preserve the inherited layout signatures and algorithms where practical; invalid/small dimensions are clamped at the backend-neutral resize boundary. Floating preserves assigned geometry, initializing a new floating client to the available content rectangle.
- The monitor rectangle represents Firefox's available content viewport. It does not represent an X11 monitor.
- The backend receives browser tab IDs and calculated content rectangles; it owns browser operations and IPC.
- `config.h` remains generated from `config.def.h`; Firefox integration options are deliberately not invented until the privileged bridge has a verified route.

## Limits and unresolved questions

- The required four-or-more simultaneously rendered native Firefox tabs are not demonstrated by Firefox's current documented Split View API, which is described for two tabs.
- To prove the target, a browser-chrome prototype must mount at least four real tab browser elements in a single Firefox window and validate input, focus, navigation, process isolation, auth, resize, and lifecycle behavior.
- Firefox version support and the supported distribution mechanism for privileged browser-chrome code remain undecided.
- Native messaging versus a socket bridge should be selected only after a privileged browser-side component exists and can be exercised.
- Detaching/reattaching tabs requires explicit handling of Firefox tab ownership and session state.

## References

- [Firefox Source Docs: gBrowser](https://firefox-source-docs.mozilla.org/browser/components/tabbrowser/docs/gbrowser.html)
- [Firefox Source Docs: gBrowser API](https://firefox-source-docs.mozilla.org/browser/components/tabbrowser/docs/api.html)
- [Mozilla: Working with the Tabs API](https://developer.mozilla.org/en-US/docs/Mozilla/Add-ons/WebExtensions/Working_with_the_Tabs_API#working_with_tab_split_views)
