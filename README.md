# Nane UI Kit

Shared theme, vector icons, buttons, badges, property grids, hierarchy rows and asset tiles for Nane Editor, Launcher, Character Studio and Vegetation Studio.

## CMake

Use the package directory from the source archive, a checkout or the `ui-kit` directory of the Nane Tools SDK. Set `NaneUiKit_DIR` to that directory when configuring the application.

```cmake
find_package(NaneUiKit 1 CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE nane::ui_kit my_imgui_target)
```

The interface target compiles the implementation into the host. Link it once per application, using the host's Dear ImGui 1.92 docking build, configuration and backends. The kit needs C++20 or newer and has no dependency on the engine. The palette supplies linear colors for an sRGB display path.

## Lifecycle

```cpp
#include <nane/ui_kit.hpp>

nane::EditorUiKit ui;
ui.initialize(); // After ImGui::CreateContext(), before the first frame.
ui.set_compact(true); // Optional.

// Inside a window each frame
if (ui.action_button("save", nane::EditorIcon::save, "Save",
                     nane::EditorButtonStyle::primary)) {
    save_document();
}

ui.shutdown(); // Before destroying the ImGui context.
```

The host owns the font atlas, texture handles and widget state. Use stable IDs for items that may be reordered. Thumbnails accept a host texture and UV rectangle, so an entire grid can share one atlas.

## Desktop style

Call `ui.use_desktop_style()` after `initialize()` to opt into compact neutral panels, square controls and blue selection highlights. `set_compact(false)` changes spacing while retaining this palette. The default theme is available to applications that omit the call.

Use `EditorUiKit::property_label()` before a hidden-label input, and `EditorUiKit::parameter()` for a number field paired with a slider. The slider uses native ImGui input for the full height of the row. Pass the projected X, Y and Z unit axes in screen coordinates to `orientation_marker()` to draw a non-interactive view indicator. `NANE_UI_KIT_DESKTOP` identifies packages with these controls.

## Updates

For local development keep the checkout next to the consuming repositories. Rebuild each consumer after changing the kit. To distribute a version, tag it and update the pinned archive and checksum in consumers. Packaged binaries include the compiled code and do not download UI updates at runtime.
