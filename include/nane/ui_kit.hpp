#pragma once

#include <imgui.h>

#include <array>
#include <cstdint>

#define NANE_UI_KIT_DESKTOP 1

namespace nane {
inline namespace ui_v1 {

enum class EditorIcon : std::uint8_t {
    brand,
    play,
    stop,
    pause,
    resume,
    external_window,
    search,
    folder,
    cube,
    model,
    ground,
    terrain,
    camera,
    light,
    environment,
    refresh,
    import_asset,
    add,
    save,
    revert,
    renderer,
    material,
    eye,
    move,
    rotate,
    scale,
    grid,
    list,
    options,
};

enum class EditorTone : std::uint8_t {
    neutral,
    primary,
    info,
    success,
    warning,
    danger,
    purple,
};

enum class EditorButtonStyle : std::uint8_t {
    quiet,
    secondary,
    primary,
    danger,
};

struct EditorTreeRowResult {
    bool selected = false;
    bool expansion_toggled = false;
};

struct EditorAssetRowResult {
    bool activated = false;
    bool double_clicked = false;
};

class EditorUiKit final {
public:
    void initialize(float font_size = 15.0F);
    // Opt in per ImGui context after initialize(). The default palette remains
    // unchanged for applications using the original kit.
    void use_desktop_style();
    void orientation_marker(ImVec2 pivot, const std::array<ImVec2, 3>& axes) const;
    static void property_label(const char* label);
    // Numeric entry and slider share a stable ID scope for undo grouping.
    static bool parameter(const char* label, float& value, float lo, float hi, const char* format = "%.2f");
    static bool parameter(const char* label, int& value, int lo, int hi);
    void set_compact(bool compact);
    [[nodiscard]] bool compact() const noexcept { return compact_; }
    void shutdown() noexcept;

    void brand_lockup(const char* product = nullptr) const;
    void panel_header(
        EditorIcon icon,
        const char* title,
        const char* description = nullptr) const;
    void section_header(
        EditorIcon icon,
        const char* label) const;

    [[nodiscard]] bool action_button(
        const char* id,
        EditorIcon icon,
        const char* label,
        EditorButtonStyle style =
            EditorButtonStyle::secondary,
        bool enabled = true,
        bool active = false,
        ImVec2 size = ImVec2{}) const;
    [[nodiscard]] bool icon_button(
        const char* id,
        EditorIcon icon,
        const char* tooltip,
        EditorButtonStyle style =
            EditorButtonStyle::quiet,
        bool enabled = true,
        bool active = false) const;

    void badge(
        const char* label,
        EditorTone tone = EditorTone::neutral) const;
    void status_text(
        const char* text,
        EditorTone tone = EditorTone::neutral) const;
    void empty_state(
        EditorIcon icon,
        const char* title,
        const char* detail) const;

    [[nodiscard]] EditorTreeRowResult hierarchy_row(
        const char* id,
        EditorIcon icon,
        const char* label,
        std::uint32_t depth,
        bool has_children,
        bool expanded,
        bool selected,
        bool visible) const;
    [[nodiscard]] EditorAssetRowResult asset_row(
        const char* id,
        EditorIcon icon,
        const char* label,
        const char* type_label,
        bool selected,
        float tile_width = 0.0F,
        ImTextureID preview = {},
        ImVec2 uv_min = {},
        ImVec2 uv_max = {1, 1}) const;

    [[nodiscard]] bool begin_property_grid(
        const char* id) const;
    void property_row(const char* label) const;
    void end_property_grid() const;
    [[nodiscard]] bool drag_vec3(
        const char* id,
        const char* label,
        float* values,
        float speed,
        float reset_value,
        float minimum = 0.0F,
        float maximum = 0.0F) const;

    void metric_card(
        const char* id,
        const char* label,
        const char* value,
        EditorTone tone = EditorTone::neutral) const;
    void viewport_badge(
        ImVec2 position,
        const char* text,
        EditorTone tone = EditorTone::neutral) const;

    [[nodiscard]] static ImVec4 color(
        EditorTone tone) noexcept;
    [[nodiscard]] static ImVec4 text_color() noexcept;
    [[nodiscard]] static ImVec4 muted_text_color() noexcept;
    [[nodiscard]] static ImVec4 border_color() noexcept;

private:
    static void draw_icon(
        ImDrawList& draw_list,
        EditorIcon icon,
        ImVec2 minimum,
        float size,
        ImU32 color,
        float thickness = 1.7F);

    bool compact_ = false;
    bool desktop_ = false;
    ImFont* body_font_ = nullptr; // Observer, owned by the host ImGui font atlas.
};

} // namespace ui_v1
} // namespace nane
