#include <nane/ui_kit.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace nane {
inline namespace ui_v1 {
namespace {

namespace desktop {
constexpr ImVec4 canvas{.016f,.016f,.016f,1};
constexpr ImVec4 panel{.037f,.037f,.037f,1};
constexpr ImVec4 strip{.026f,.026f,.026f,1};
constexpr ImVec4 bar{.044f,.044f,.044f,1};
constexpr ImVec4 accent{.055f,.114f,.164f,1};
constexpr ImVec4 blue{.34f,.62f,.82f,1};
constexpr ImVec4 muted{.415f,.44f,.47f,1};
constexpr ImVec4 edge{.012f,.012f,.012f,1};

void apply_desktop_style() {
    auto& s = ImGui::GetStyle();
    s.WindowPadding = {9,6};
    s.FramePadding = {6,3};
    s.CellPadding = {6,3};
    s.ItemSpacing = {6,4};
    s.WindowRounding = s.TabRounding = s.FrameRounding = s.PopupRounding = s.ChildRounding = 0;
    s.GrabRounding = s.ScrollbarRounding = 1;
    s.FrameBorderSize = s.PopupBorderSize = 1;
    s.TabBorderSize = s.WindowBorderSize = 0;
    s.ScrollbarSize = 12;
    s.DockingSeparatorSize = 2;
    auto* c = s.Colors;
    c[ImGuiCol_Text] = {.75f,.77f,.8f,1};
    c[ImGuiCol_TextDisabled] = muted;
    c[ImGuiCol_WindowBg] = c[ImGuiCol_ChildBg] = panel;
    c[ImGuiCol_PopupBg] = c[ImGuiCol_TitleBgActive] = c[ImGuiCol_MenuBarBg] = bar;
    c[ImGuiCol_Border] = c[ImGuiCol_Separator] = c[ImGuiCol_DockingEmptyBg] = edge;
    c[ImGuiCol_BorderShadow] = {0,0,0,0};
    c[ImGuiCol_TitleBg] = c[ImGuiCol_TableHeaderBg] = c[ImGuiCol_ScrollbarBg] = strip;
    c[ImGuiCol_Tab] = c[ImGuiCol_TabDimmed] = strip;
    c[ImGuiCol_TabSelected] = c[ImGuiCol_TabDimmedSelected] = {.062f,.062f,.062f,1};
    c[ImGuiCol_TabDimmedSelectedOverline] = accent;
    c[ImGuiCol_DockingPreview] = {.09f,.22f,.32f,.67f};
    c[ImGuiCol_FrameBg] = c[ImGuiCol_TableRowBg] = canvas;
    c[ImGuiCol_FrameBgHovered] = {.06f,.068f,.075f,1};
    c[ImGuiCol_FrameBgActive] = {.04f,.054f,.062f,1};
    c[ImGuiCol_Button] = {.069f,.069f,.069f,1};
    c[ImGuiCol_ButtonHovered] = c[ImGuiCol_HeaderHovered] = c[ImGuiCol_TabHovered] =
        {.092f,.117f,.135f,1};
    c[ImGuiCol_Header] = c[ImGuiCol_ButtonActive] = c[ImGuiCol_SliderGrab] = accent;
    c[ImGuiCol_TextSelectedBg] = c[ImGuiCol_HeaderActive] = {.08f,.17f,.24f,1};
    c[ImGuiCol_CheckMark] = c[ImGuiCol_NavCursor] = c[ImGuiCol_TabSelectedOverline] =
        c[ImGuiCol_SliderGrabActive] = c[ImGuiCol_SeparatorHovered] = blue;
    c[ImGuiCol_ScrollbarGrab] = {.12f,.12f,.12f,1};
    c[ImGuiCol_ScrollbarGrabActive] = c[ImGuiCol_ScrollbarGrabHovered] = {.19f,.19f,.19f,1};
}

} // namespace desktop

[[nodiscard]] ImVec4 rgba(
    const int red,
    const int green,
    const int blue,
    const int alpha = 255) noexcept {
    constexpr float inverse_byte = 1.0F / 255.0F;
    const auto srgb_to_linear = [](const int component) noexcept {
        constexpr float inverse_component =
            1.0F / 255.0F;
        const float srgb =
            static_cast<float>(component) *
            inverse_component;
        return srgb <= 0.04045F
            ? srgb / 12.92F
            : std::pow(
                (srgb + 0.055F) / 1.055F,
                2.4F);
    };
    return ImVec4(
        srgb_to_linear(red),
        srgb_to_linear(green),
        srgb_to_linear(blue),
        static_cast<float>(alpha) * inverse_byte);
}

[[nodiscard]] ImVec4 with_alpha(
    ImVec4 color,
    const float alpha) noexcept {
    color.w *= alpha;
    return color;
}

[[nodiscard]] ImVec4 mix(
    const ImVec4 lhs,
    const ImVec4 rhs,
    const float amount) noexcept {
    const float clamped = std::clamp(amount, 0.0F, 1.0F);
    return ImVec4(
        lhs.x + (rhs.x - lhs.x) * clamped,
        lhs.y + (rhs.y - lhs.y) * clamped,
        lhs.z + (rhs.z - lhs.z) * clamped,
        lhs.w + (rhs.w - lhs.w) * clamped);
}

[[nodiscard]] ImU32 packed(
    ImVec4 color,
    const float alpha = 1.0F) noexcept {
    color.w *= alpha * ImGui::GetStyle().Alpha;
    return ImGui::ColorConvertFloat4ToU32(color);
}

[[nodiscard]] ImVec4 surface_canvas() noexcept {
    static const ImVec4 value = rgba(16, 21, 25);
    return value;
}

[[nodiscard]] ImVec4 surface_deep() noexcept {
    static const ImVec4 value = rgba(25, 31, 36);
    return value;
}

[[nodiscard]] ImVec4 surface_panel() noexcept {
    static const ImVec4 value = rgba(34, 42, 48);
    return value;
}

[[nodiscard]] ImVec4 surface_hovered() noexcept {
    static const ImVec4 value = rgba(44, 55, 62);
    return value;
}

[[nodiscard]] ImVec4 surface_active() noexcept {
    static const ImVec4 value = rgba(32, 65, 61);
    return value;
}

[[nodiscard]] ImVec4 paper() noexcept {
    static const ImVec4 value = rgba(234, 244, 240);
    return value;
}

[[nodiscard]] ImVec4 mist() noexcept {
    static const ImVec4 value = rgba(169, 189, 187);
    return value;
}

[[nodiscard]] ImVec4 muted() noexcept {
    static const ImVec4 value = rgba(143, 161, 168);
    return value;
}

[[nodiscard]] ImVec4 divider() noexcept {
    static const ImVec4 value = rgba(51, 62, 69);
    return value;
}

[[nodiscard]] ImVec4 mint() noexcept {
    static const ImVec4 value = rgba(112, 225, 191);
    return value;
}

[[nodiscard]] ImVec4 sky() noexcept {
    static const ImVec4 value = rgba(142, 189, 250);
    return value;
}

[[nodiscard]] ImVec4 success() noexcept {
    static const ImVec4 value = rgba(121, 218, 176);
    return value;
}

[[nodiscard]] ImVec4 tangerine() noexcept {
    static const ImVec4 value = rgba(255, 150, 107);
    return value;
}

[[nodiscard]] ImVec4 danger() noexcept {
    static const ImVec4 value = rgba(255, 135, 140);
    return value;
}

[[nodiscard]] ImVec4 lavender() noexcept {
    static const ImVec4 value = rgba(185, 168, 243);
    return value;
}

[[nodiscard]] bool point_inside(
    const ImVec2 point,
    const ImVec2 minimum,
    const ImVec2 maximum) noexcept {
    return point.x >= minimum.x && point.y >= minimum.y &&
        point.x < maximum.x && point.y < maximum.y;
}

[[nodiscard]] ImVec2 add(
    const ImVec2 lhs,
    const float x,
    const float y) noexcept {
    return ImVec2(lhs.x + x, lhs.y + y);
}

[[nodiscard]] std::optional<std::filesystem::path>
find_editor_font() {
#if defined(_WIN32)
    std::array<char, MAX_PATH + 1U> windows_directory{};
    const UINT length = GetWindowsDirectoryA(
        windows_directory.data(),
        static_cast<UINT>(windows_directory.size()));
    if (length > 0U &&
        static_cast<std::size_t>(length) <
            windows_directory.size()) {
        const std::filesystem::path candidate =
            std::filesystem::path(windows_directory.data()) /
            "Fonts" /
            "segoeui.ttf";
        std::error_code filesystem_error;
        if (std::filesystem::is_regular_file(
                candidate, filesystem_error) &&
            !filesystem_error) {
            return candidate;
        }
    }
#else
    constexpr std::array<const char*, 3U> candidates{
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/"
        "LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf",
    };
    for (const char* const path : candidates) {
        std::error_code filesystem_error;
        const std::filesystem::path candidate(path);
        if (std::filesystem::is_regular_file(
                candidate, filesystem_error) &&
            !filesystem_error) {
            return candidate;
        }
    }
#endif
    return std::nullopt;
}

} // namespace

void EditorUiKit::initialize(const float font_size) {
    desktop_ = false;
    ImGuiIO& io = ImGui::GetIO();
    ImFontConfig font_config{};
    font_config.SizePixels = font_size;
    font_config.PixelSnapH = false;
    font_config.RasterizerMultiply = 1.06F;
    if (const auto font_path = find_editor_font()) {
        const std::string encoded_path =
            font_path->string();
        body_font_ = io.Fonts->AddFontFromFileTTF(
            encoded_path.c_str(),
            font_config.SizePixels,
            &font_config,
            io.Fonts->GetGlyphRangesCyrillic());
    }
    if (body_font_ == nullptr) {
        body_font_ =
            io.Fonts->AddFontDefaultVector(&font_config);
    }
    if (body_font_ != nullptr) {
        io.FontDefault = body_font_;
    }

    ImGuiStyle& style = ImGui::GetStyle();
    style.FontSizeBase = font_size;
    style.Alpha = 1.0F;
    style.DisabledAlpha = 0.52F;
    style.WindowRounding = 6.0F;
    style.WindowBorderSize = 1.0F;
    style.WindowMinSize = ImVec2(120.0F, 64.0F);
    style.ChildRounding = 5.0F;
    style.ChildBorderSize = 1.0F;
    style.PopupRounding = 6.0F;
    style.PopupBorderSize = 1.0F;
    style.FrameRounding = 5.0F;
    style.FrameBorderSize = 0.0F;
    style.ItemInnerSpacing = ImVec2(6.0F, 5.0F);
    style.IndentSpacing = 18.0F;
    style.ColumnsMinSpacing = 8.0F;
    style.ScrollbarSize = 11.0F;
    style.ScrollbarRounding = 8.0F;
    style.GrabMinSize = 10.0F;
    style.GrabRounding = 4.0F;
    style.TabRounding = 4.0F;
    style.TabBorderSize = 0.0F;
    style.TabBarBorderSize = 1.0F;
    style.TabBarOverlineSize = 2.0F;
    style.SeparatorTextBorderSize = 1.0F;
    style.SeparatorTextAlign = ImVec2(0.0F, 0.5F);
    style.SeparatorTextPadding = ImVec2(8.0F, 4.0F);
    style.DockingSeparatorSize = 3.0F;
    set_compact(false);

    ImVec4* const colors = style.Colors;
    colors[ImGuiCol_Text] = paper();
    colors[ImGuiCol_TextDisabled] = muted();
    colors[ImGuiCol_WindowBg] = surface_deep();
    colors[ImGuiCol_ChildBg] = surface_deep();
    colors[ImGuiCol_PopupBg] = with_alpha(surface_panel(), 0.98F);
    colors[ImGuiCol_Border] = divider();
    colors[ImGuiCol_BorderShadow] = rgba(0, 0, 0, 0);
    colors[ImGuiCol_FrameBg] = surface_canvas();
    colors[ImGuiCol_FrameBgHovered] = surface_hovered();
    colors[ImGuiCol_FrameBgActive] = surface_active();
    colors[ImGuiCol_TitleBg] = surface_canvas();
    colors[ImGuiCol_TitleBgActive] = surface_deep();
    colors[ImGuiCol_TitleBgCollapsed] = surface_canvas();
    colors[ImGuiCol_MenuBarBg] = surface_deep();
    colors[ImGuiCol_ScrollbarBg] = surface_deep();
    colors[ImGuiCol_ScrollbarGrab] = surface_active();
    colors[ImGuiCol_ScrollbarGrabHovered] =
        mix(surface_active(), mint(), 0.22F);
    colors[ImGuiCol_ScrollbarGrabActive] =
        mix(surface_active(), mint(), 0.38F);
    colors[ImGuiCol_CheckMark] = mint();
    colors[ImGuiCol_SliderGrab] = mix(surface_active(), mint(), 0.16F);
    colors[ImGuiCol_SliderGrabActive] = mix(surface_active(), mint(), 0.28F);
    colors[ImGuiCol_Button] = surface_panel();
    colors[ImGuiCol_ButtonHovered] = surface_hovered();
    colors[ImGuiCol_ButtonActive] = surface_active();
    colors[ImGuiCol_Header] = surface_panel();
    colors[ImGuiCol_HeaderHovered] =
        mix(surface_hovered(), mint(), 0.18F);
    colors[ImGuiCol_HeaderActive] =
        mix(surface_active(), mint(), 0.24F);
    colors[ImGuiCol_Separator] = divider();
    colors[ImGuiCol_SeparatorHovered] = sky();
    colors[ImGuiCol_SeparatorActive] = mint();
    colors[ImGuiCol_ResizeGrip] =
        with_alpha(mint(), 0.18F);
    colors[ImGuiCol_ResizeGripHovered] =
        with_alpha(mint(), 0.55F);
    colors[ImGuiCol_ResizeGripActive] = mint();
    colors[ImGuiCol_InputTextCursor] = mint();
    colors[ImGuiCol_TabHovered] = surface_hovered();
    colors[ImGuiCol_Tab] = surface_deep();
    colors[ImGuiCol_TabSelected] = surface_panel();
    colors[ImGuiCol_TabSelectedOverline] = mint();
    colors[ImGuiCol_TabDimmed] = surface_canvas();
    colors[ImGuiCol_TabDimmedSelected] = surface_deep();
    colors[ImGuiCol_TabDimmedSelectedOverline] = mint();
    colors[ImGuiCol_DockingPreview] =
        with_alpha(mint(), 0.55F);
    colors[ImGuiCol_DockingEmptyBg] = surface_canvas();
    colors[ImGuiCol_PlotLines] = sky();
    colors[ImGuiCol_PlotLinesHovered] = mint();
    colors[ImGuiCol_PlotHistogram] = success();
    colors[ImGuiCol_PlotHistogramHovered] = tangerine();
    colors[ImGuiCol_TableHeaderBg] = surface_panel();
    colors[ImGuiCol_TableBorderStrong] = divider();
    colors[ImGuiCol_TableBorderLight] =
        with_alpha(divider(), 0.55F);
    colors[ImGuiCol_TableRowBg] = rgba(0, 0, 0, 0);
    colors[ImGuiCol_TableRowBgAlt] =
        with_alpha(surface_panel(), 0.32F);
    colors[ImGuiCol_TextLink] = mint();
    colors[ImGuiCol_TextSelectedBg] =
        with_alpha(mint(), 0.32F);
    colors[ImGuiCol_TreeLines] = muted();
    colors[ImGuiCol_DragDropTarget] = sky();
    colors[ImGuiCol_NavCursor] = mint();
    colors[ImGuiCol_NavWindowingHighlight] =
        with_alpha(mint(), 0.70F);
    colors[ImGuiCol_NavWindowingDimBg] =
        rgba(10, 15, 18, 170);
    colors[ImGuiCol_ModalWindowDimBg] =
        rgba(10, 15, 18, 190);

    if ((io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) != 0) {
        style.WindowRounding = 0.0F;
        colors[ImGuiCol_WindowBg].w = 1.0F;
    }
}

void EditorUiKit::shutdown() noexcept {
    body_font_ = nullptr;
}

namespace {
float property_column(float width, float text) {
    return std::max(text + 9.F, std::clamp(width * .29F, 114.F, 162.F));
}

template<class T>
bool draw_parameter(const char* label, T& value, T lo, T hi, const char* fmt, ImGuiDataType type) {
    const float width = ImGui::GetContentRegionAvail().x;
    const float text = ImGui::CalcTextSize(label).x;
    const float column = property_column(width, text);
    constexpr auto flags = ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_NoRoundToFormat;
    if (width < column + 105.F) {
        ImGui::SetNextItemWidth(std::max(36.F, width - text - 8.F));
        return ImGui::SliderScalar(label, type, &value, &lo, &hi, fmt, flags);
    }
    ImGui::PushID(label);
    EditorUiKit::property_label(label);
    ImGui::SetNextItemWidth(68.F);
    const float range = float(hi) - float(lo);
    ImGui::BeginDisabled(range <= 0.F);
    const bool typed = ImGui::DragScalar("##number", type, &value, range / 500.F, &lo, &hi, fmt, flags);
    ImGui::SameLine(0, 5);
    ImGui::SetNextItemWidth(-1.F);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.F);
    ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 6.F);
    for (const auto color : {ImGuiCol_FrameBg, ImGuiCol_FrameBgHovered, ImGuiCol_FrameBgActive,
                             ImGuiCol_SliderGrab, ImGuiCol_SliderGrabActive})
        ImGui::PushStyleColor(color, ImVec4{0,0,0,0});
    // Keep native hit testing and keyboard control over the full row height.
    const bool moved = ImGui::SliderScalar("##track", type, &value, &lo, &hi, "", flags | ImGuiSliderFlags_NoInput);
    ImGui::PopStyleColor(5);
    ImGui::PopStyleVar(2);
    const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    if (ImGui::IsItemVisible() && b.x - a.x > 12.F) {
        auto& draw = *ImGui::GetWindowDrawList();
        const float y = std::floor((a.y + b.y) * .5F);
        const float t = range > 0.F ? std::clamp((float(value) - float(lo)) / range, 0.F, 1.F) : 0.F;
        const float handle = std::floor(a.x + 5.F + (b.x - a.x - 10.F) * t);
        const auto outline = ImGui::GetColorU32(ImVec4{.006F,.006F,.006F,1.F});
        draw.AddRectFilled({a.x,y-2}, {b.x,y+2}, outline);
        draw.AddRectFilled({a.x+1,y-1}, {handle,y+1}, ImGui::GetColorU32(ImVec4{.065F,.147F,.215F,1.F}));
        draw.AddRectFilled({handle-3,y-8}, {handle+3,y+8}, outline);
        draw.AddRectFilled({handle-2,y-7}, {handle+2,y+7}, ImGui::GetColorU32(
            ImGui::IsItemActive() || ImGui::IsItemHovered() || ImGui::IsItemFocused()
            ? ImGui::GetStyleColorVec4(ImGuiCol_SliderGrabActive) : ImVec4{.3F,.3F,.3F,1.F}));
    }
    ImGui::EndDisabled();
    ImGui::PopID();
    return typed || moved;
}
} // namespace

void EditorUiKit::property_label(const char* label) {
    const float width = ImGui::GetContentRegionAvail().x;
    const float text = ImGui::CalcTextSize(label).x;
    const float column = property_column(width, text);
    if (width < column + 80.F) {
        ImGui::TextUnformatted(label);
        ImGui::SetNextItemWidth(-1.F);
        return;
    }
    const float x = ImGui::GetCursorPosX() + column;
    ImGui::SetCursorPosX(x - text - 9.F);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    ImGui::SameLine(x);
    ImGui::SetNextItemWidth(-1.F);
}

bool EditorUiKit::parameter(const char* label, float& value, float lo, float hi, const char* format) {
    return draw_parameter(label, value, lo, hi, format, ImGuiDataType_Float);
}

bool EditorUiKit::parameter(const char* label, int& value, int lo, int hi) {
    return draw_parameter(label, value, lo, hi, "%d", ImGuiDataType_S32);
}

void EditorUiKit::orientation_marker(ImVec2 pivot, const std::array<ImVec2, 3>& axes) const {
    auto& d = *ImGui::GetWindowDrawList();
    const auto axis = [&](std::size_t k, const char* label, ImU32 col) {
        const ImVec2 v = axes[k];
        const auto along = [&](float t) { return ImVec2{pivot.x+t*v.x, pivot.y+t*v.y}; };
        d.AddLine(pivot, along(-18.F), IM_COL32(135,135,135,120), 1.F);
        d.AddLine(pivot, along(27.F), IM_COL32(4,4,4,190), 3.F);
        d.AddLine(pivot, along(27.F), col, 1.4F);
        const auto a = along(25.F);
        d.AddTriangleFilled(along(32.F), {a.x-3*v.y,a.y+3*v.x}, {a.x+3*v.y,a.y-3*v.x}, col);
        const auto text = along(41.F);
        if (v.x*v.x + v.y*v.y > .06F) {
            d.AddText({text.x-3,text.y-7}, IM_COL32(3,3,3,255), label);
            d.AddText({text.x-4,text.y-8}, col, label);
        }
    };
    axis(0, "X", IM_COL32(242,62,47,255));
    axis(1, "Y", IM_COL32(110,203,43,255));
    axis(2, "Z", IM_COL32(53,144,248,255));
    d.AddRectFilled({pivot.x-2,pivot.y-2},{pivot.x+2,pivot.y+2},IM_COL32_WHITE);
}

void EditorUiKit::use_desktop_style() {
    desktop_ = true;
    desktop::apply_desktop_style();
    set_compact(true);
}

void EditorUiKit::set_compact(const bool compact) {
    compact_ = compact;
    ImGuiStyle& style = ImGui::GetStyle();
    if (desktop_ && compact) {
        style.WindowPadding = {8, 5};
        style.FramePadding = {6, 3};
        style.ItemSpacing = {5, 3};
        style.CellPadding = {4, 2};
        return;
    }
    style.WindowPadding = compact ? ImVec2(8, 6) : ImVec2(12, 10);
    style.FramePadding = compact ? ImVec2(6, 4) : ImVec2(8, 6);
    style.ItemSpacing = compact ? ImVec2(5, 3) : ImVec2(7, 5);
    style.CellPadding = compact ? ImVec2(4, 2) : ImVec2(6, 4);
}

void EditorUiKit::brand_lockup(const char* const product) const {
    const float height = ImGui::GetFrameHeight();
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    const float name_x = height + 6.0F;
    const float suffix_x = name_x + ImGui::CalcTextSize("nane").x + 8.0F;
    ImGui::Dummy(ImVec2(suffix_x + (product ? ImGui::CalcTextSize(product).x : 0.0F), height));
    ImDrawList& draw = *ImGui::GetWindowDrawList();
    draw.AddRectFilled(origin, add(origin, height, height), packed(surface_canvas()), 6.0F);
    draw_icon(draw, EditorIcon::brand, add(origin, 4, 4), height - 8.0F, packed(mint()));
    const float y = (height - ImGui::GetFontSize()) * 0.5F;
    draw.AddText(add(origin, name_x, y), packed(paper()), "nane");
    if (product) draw.AddText(add(origin, suffix_x, y), packed(mist()), product);
}

void EditorUiKit::panel_header(
    const EditorIcon icon,
    const char* const title,
    const char* const description) const {
    if (desktop_) {
        section_header(icon, title);
        if (description && *description && ImGui::IsItemHovered()) ImGui::SetTooltip("%s", description);
        return;
    }
    const float height =
        description != nullptr && description[0] != '\0'
        ? 43.0F
        : 31.0F;
    const ImVec2 minimum = ImGui::GetCursorScreenPos();
    const float width = ImGui::GetContentRegionAvail().x;
    ImGui::Dummy(ImVec2(width, height));

    ImDrawList& draw_list = *ImGui::GetWindowDrawList();
    draw_list.AddRectFilled(
        minimum,
        add(minimum, 3.0F, height - 7.0F),
        packed(mint()),
        2.0F);
    draw_icon(
        draw_list,
        icon,
        add(minimum, 11.0F, 2.0F),
        17.0F,
        packed(sky()));
    ImFont* const font =
        body_font_ != nullptr ? body_font_ : ImGui::GetFont();
    draw_list.AddText(
        font,
        15.5F,
        add(minimum, 37.0F, 1.0F),
        packed(paper()),
        title);
    if (description != nullptr && description[0] != '\0') {
        draw_list.AddText(
            font,
            12.5F,
            add(minimum, 37.0F, 21.0F),
            packed(mist()),
            description);
    }
    draw_list.AddLine(
        add(minimum, 0.0F, height - 1.0F),
        add(minimum, width, height - 1.0F),
        packed(divider(), 0.68F),
        1.0F);
}

void EditorUiKit::section_header(
    const EditorIcon icon,
    const char* const label) const {
    if (desktop_) {
        auto& draw = *ImGui::GetWindowDrawList();
        const auto a = ImGui::GetCursorScreenPos();
        const float height = ImGui::GetFrameHeight();
        ImGui::Dummy({std::max(1.F, ImGui::GetContentRegionAvail().x), height});
        const auto b = ImGui::GetItemRectMax();
        draw.AddRectFilled(a, b, packed(desktop::strip));
        draw_icon(draw, icon, add(a, 5, (height-14)*.5F), 14.F, packed(desktop::muted), 1.35F);
        draw.AddText(add(a, 25, (height-ImGui::GetFontSize())*.5F), ImGui::GetColorU32(ImGuiCol_Text), label);
        return;
    }
    const float height = 27.0F;
    const ImVec2 minimum = ImGui::GetCursorScreenPos();
    const float width = ImGui::GetContentRegionAvail().x;
    const ImVec2 text_size = ImGui::CalcTextSize(label);
    ImGui::Dummy(ImVec2(width, height));

    ImDrawList& draw_list = *ImGui::GetWindowDrawList();
    draw_icon(
        draw_list,
        icon,
        add(minimum, 1.0F, 4.0F),
        15.0F,
        packed(mist()),
        1.5F);
    draw_list.AddText(
        add(minimum, 23.0F, 3.0F),
        packed(paper()),
        label);
    const float line_start =
        std::min(width, 31.0F + text_size.x);
    draw_list.AddLine(
        add(minimum, line_start, 12.0F),
        add(minimum, width, 12.0F),
        packed(divider(), 0.72F),
        1.0F);
}

bool EditorUiKit::action_button(
    const char* const id,
    const EditorIcon icon,
    const char* const label,
    const EditorButtonStyle button_style,
    const bool enabled,
    const bool active,
    ImVec2 size) const {
    const float height = std::max(
        ImGui::GetFrameHeight(), compact_ ? 26.0F : 30.0F);
    const float icon_size = 15.0F;
    const bool has_label = label != nullptr && label[0] != '\0';
    const ImVec2 text_size =
        has_label ? ImGui::CalcTextSize(label) : ImVec2{};
    if (size.x < 0.0F) {
        size.x = std::max(1.0F, ImGui::GetContentRegionAvail().x);
    } else if (size.x == 0.0F) {
        size.x = has_label
            ? 11.0F + icon_size + 7.0F + text_size.x + 11.0F
            : height;
    }
    if (size.y <= 0.0F) {
        size.y = height;
    }

    ImGui::PushID(id);
    if (!enabled) {
        ImGui::BeginDisabled();
    }
    const bool activated =
        ImGui::InvisibleButton("##button", size, ImGuiButtonFlags_EnableNav);
    const bool hovered = enabled && ImGui::IsItemHovered();
    const bool held = enabled && ImGui::IsItemActive();
    const bool focused = enabled && ImGui::IsItemFocused();
    const ImVec2 minimum = ImGui::GetItemRectMin();
    const ImVec2 maximum = ImGui::GetItemRectMax();
    if (!enabled) {
        ImGui::EndDisabled();
    }
    ImGui::PopID();

    ImVec4 background = surface_panel();
    ImVec4 foreground = paper();
    ImVec4 border = divider();
    switch (button_style) {
    case EditorButtonStyle::quiet:
        background = rgba(0, 0, 0, 0);
        border = rgba(0, 0, 0, 0);
        break;
    case EditorButtonStyle::secondary:
        break;
    case EditorButtonStyle::primary:
        background = mint();
        foreground = rgba(20, 33, 41);
        border = background;
        break;
    case EditorButtonStyle::danger:
        background =
            mix(surface_panel(), danger(), 0.26F);
        foreground = danger();
        border = mix(divider(), danger(), 0.48F);
        break;
    }
    if (active) {
        background = surface_active();
        foreground = mint();
        border = surface_active();
    } else if (button_style == EditorButtonStyle::primary) {
        if (held) background = rgba(86, 189, 159);
        else if (hovered) background = rgba(148, 239, 212);
    } else if (hovered || held) {
        background = held ? surface_active() : surface_hovered();
    }
    if (desktop_) {
        const bool quiet = button_style == EditorButtonStyle::quiet;
        background = quiet ? ImVec4{} : ImGui::GetStyleColorVec4(ImGuiCol_Button);
        border = quiet ? ImVec4{} : desktop::edge;
        foreground = ImGui::GetStyleColorVec4(ImGuiCol_Text);
        if (button_style == EditorButtonStyle::primary || active) background = desktop::accent;
        if (button_style == EditorButtonStyle::danger) foreground = danger();
        if (active) foreground = desktop::blue;
        if (hovered) background = ImGui::GetStyleColorVec4(held ? ImGuiCol_ButtonActive : ImGuiCol_ButtonHovered);
    }
    if (focused && ImGui::GetIO().NavVisible) border = sky();
    const float alpha = enabled ? 1.0F : 0.42F;

    ImDrawList& draw_list = *ImGui::GetWindowDrawList();
    draw_list.AddRectFilled(
        minimum,
        maximum,
        packed(background, alpha),
        desktop_ ? 0.F : 5.F);
    if (border.w > 0.0F) {
        draw_list.AddRect(
            minimum,
            maximum,
            packed(border, alpha),
            desktop_ ? 0.F : 5.F,
            0,
            1.0F);
    }
    draw_list.PushClipRect(minimum, maximum, true);
    const float content_width = has_label
        ? icon_size + 7.0F + text_size.x
        : icon_size;
    const float content_x = minimum.x + (button_style == EditorButtonStyle::quiet && has_label &&
        size.x > content_width + 24.0F ? 12.0F : (size.x - content_width) * 0.5F);
    const float icon_y =
        minimum.y + (size.y - icon_size) * 0.5F;
    draw_icon(
        draw_list,
        icon,
        ImVec2(content_x, icon_y),
        icon_size,
        packed(foreground, alpha),
        1.65F);
    if (has_label) {
        draw_list.AddText(
            ImVec2(
                content_x + icon_size + 7.0F,
                minimum.y + (size.y - text_size.y) * 0.5F),
            packed(foreground, alpha),
            label);
    }
    draw_list.PopClipRect();
    return enabled && activated;
}

bool EditorUiKit::icon_button(
    const char* const id,
    const EditorIcon icon,
    const char* const tooltip,
    const EditorButtonStyle button_style,
    const bool enabled,
    const bool active) const {
    const bool clicked = action_button(
        id,
        icon,
        "",
        button_style,
        enabled,
        active);
    if (tooltip != nullptr &&
        tooltip[0] != '\0' &&
        ImGui::IsItemHovered(
            ImGuiHoveredFlags_AllowWhenDisabled)) {
        ImGui::SetTooltip("%s", tooltip);
    }
    return clicked;
}

void EditorUiKit::badge(
    const char* const label,
    const EditorTone tone) const {
    const ImVec2 text_size = ImGui::CalcTextSize(label);
    const ImVec2 size(text_size.x + 15.0F, text_size.y + 4.0F);
    const ImVec2 minimum = ImGui::GetCursorScreenPos();
    ImGui::Dummy(size);

    const ImVec4 accent = color(tone);
    ImDrawList& draw_list = *ImGui::GetWindowDrawList();
    draw_list.AddRectFilled(
        minimum,
        add(minimum, size.x, size.y),
        packed(mix((desktop_ ? desktop::canvas : surface_deep()), accent, 0.10F)),
        desktop_ ? 0.F : 4.F);
    draw_list.AddText(
        add(minimum, 7.5F, 2.0F),
        packed(accent),
        label);
}

void EditorUiKit::status_text(
    const char* const text,
    const EditorTone tone) const {
    ImGui::PushStyleColor(ImGuiCol_Text, color(tone));
    ImGui::TextWrapped("%s", text);
    ImGui::PopStyleColor();
}

void EditorUiKit::empty_state(
    const EditorIcon icon,
    const char* const title,
    const char* const detail) const {
    const float width = ImGui::GetContentRegionAvail().x;
    const ImVec2 minimum = ImGui::GetCursorScreenPos();
    const float height = 86.0F;
    ImGui::Dummy(ImVec2(width, height));

    ImDrawList& draw_list = *ImGui::GetWindowDrawList();
    const float center_x = minimum.x + width * 0.5F;
    draw_list.AddCircleFilled(
        ImVec2(center_x, minimum.y + 23.0F),
        18.0F,
        packed((desktop_ ? desktop::panel : surface_panel())));
    draw_icon(
        draw_list,
        icon,
        ImVec2(center_x - 8.0F, minimum.y + 15.0F),
        16.0F,
        packed(mist()));
    const ImVec2 title_size = ImGui::CalcTextSize(title);
    draw_list.AddText(
        ImVec2(
            center_x - title_size.x * 0.5F,
            minimum.y + 47.0F),
        packed(paper()),
        title);
    const ImVec2 detail_size = ImGui::CalcTextSize(detail);
    draw_list.AddText(
        ImVec2(
            center_x - detail_size.x * 0.5F,
            minimum.y + 66.0F),
        packed(mist()),
        detail);
}

EditorTreeRowResult EditorUiKit::hierarchy_row(
    const char* const id,
    const EditorIcon icon,
    const char* const label,
    const std::uint32_t depth,
    const bool has_children,
    const bool expanded,
    const bool selected,
    const bool visible) const {
    const float row_height = std::max(ImGui::GetFontSize() + 5.0F, compact_ ? 22.0F : 25.0F);
    constexpr float indent_width = 15.0F;
    const float width = std::max(1.0F, ImGui::GetContentRegionAvail().x);
    ImGui::PushID(id);
    const bool activated = ImGui::InvisibleButton(
        "##hierarchy-row", ImVec2(width, row_height));
    const bool hovered = ImGui::IsItemHovered();
    const bool focused = ImGui::IsItemFocused();
    const ImVec2 minimum = ImGui::GetItemRectMin();
    const ImVec2 maximum = ImGui::GetItemRectMax();
    ImGui::PopID();

    ImDrawList& draw_list = *ImGui::GetWindowDrawList();
    if (selected || hovered) {
        const ImVec4 background = selected
            ? (desktop_ ? desktop::accent : surface_active())
            : with_alpha((desktop_ ? desktop::panel : surface_panel()), 0.72F);
        draw_list.AddRectFilled(
            minimum, maximum, packed(background), desktop_ ? 0.F : 4.F);
    }
    if (selected) {
        draw_list.AddRectFilled(
            minimum,
            ImVec2(minimum.x + 2.0F, maximum.y),
            packed((desktop_ ? desktop::blue : mint())),
            2.0F);
    }
    if (focused && ImGui::GetIO().NavVisible) {
        draw_list.AddRect(
            minimum,
            maximum,
            packed(sky(), 0.78F),
            desktop_ ? 0.F : 4.F);
    }

    const std::uint32_t bounded_depth =
        std::min(depth, 32U);
    for (std::uint32_t level = 0U;
         level < bounded_depth;
         ++level) {
        const float guide_x = minimum.x + 8.0F +
            static_cast<float>(level) * indent_width;
        draw_list.AddLine(
            ImVec2(guide_x, minimum.y),
            ImVec2(guide_x, maximum.y),
            packed((desktop_ ? desktop::edge : divider()), 0.44F));
    }

    const float content_x = minimum.x + 5.0F +
        static_cast<float>(bounded_depth) * indent_width;
    const ImVec2 chevron_minimum(
        content_x,
        minimum.y + 5.0F);
    const ImVec2 chevron_maximum(
        content_x + 16.0F,
        minimum.y + 22.0F);
    if (has_children) {
        const ImU32 chevron_color = packed(
            hovered ? paper() : mist());
        if (expanded) {
            draw_list.AddTriangleFilled(
                add(chevron_minimum, 3.0F, 5.0F),
                add(chevron_minimum, 12.0F, 5.0F),
                add(chevron_minimum, 7.5F, 10.0F),
                chevron_color);
        } else {
            draw_list.AddTriangleFilled(
                add(chevron_minimum, 5.0F, 3.0F),
                add(chevron_minimum, 10.0F, 7.5F),
                add(chevron_minimum, 5.0F, 12.0F),
                chevron_color);
        }
    }

    const ImVec4 icon_color =
        selected ? (desktop_ ? desktop::blue : mint()) : icon == EditorIcon::folder
        ? mist()
        : icon == EditorIcon::light
        ? tangerine()
        : icon == EditorIcon::environment
        ? sky()
        : icon == EditorIcon::camera
        ? lavender()
        : sky();
    draw_icon(
        draw_list,
        icon,
        ImVec2(content_x + 19.0F, minimum.y + 5.0F),
        16.0F,
        packed(icon_color, visible ? 1.0F : 0.44F),
        1.55F);
    const ImVec2 label_minimum(
        content_x + 42.0F,
        minimum.y + 4.0F);
    const float label_maximum_x =
        std::max(label_minimum.x, maximum.x - 18.0F);
    draw_list.PushClipRect(
        ImVec2(label_minimum.x, minimum.y),
        ImVec2(label_maximum_x, maximum.y),
        true);
    draw_list.AddText(
        label_minimum,
        packed(
            selected && !desktop_ ? mint() : paper(),
            visible ? 1.0F : 0.48F),
        label);
    draw_list.PopClipRect();
    const ImVec2 eye(maximum.x - 17.0F, minimum.y + (row_height - 14.0F) * 0.5F);
    draw_icon(draw_list, EditorIcon::eye, eye, 14.0F, packed(selected ? (desktop_ ? desktop::blue : mint()) : muted()), 1.25F);
    if (!visible) draw_list.AddLine(eye, add(eye, 14, 14), packed(muted()), 1.5F);

    EditorTreeRowResult result{};
    if (activated) {
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        if (has_children &&
            point_inside(mouse, chevron_minimum, chevron_maximum)) {
            result.expansion_toggled = true;
        } else {
            result.selected = true;
        }
    }
    if (hovered &&
        ImGui::CalcTextSize(label).x >
            label_maximum_x - label_minimum.x) {
        ImGui::SetTooltip("%s", label);
    }
    return result;
}

EditorAssetRowResult EditorUiKit::asset_row(
    const char* const id,
    const EditorIcon icon,
    const char* const label,
    const char* const type_label,
    const bool selected,
    const float tile_width, ImTextureID preview, ImVec2 uv_min, ImVec2 uv_max) const {
    const float row_height = tile_width > 0 ? (compact_ ? 62.0F : 77.0F) : 31.0F;
    const float width = tile_width > 0 ? tile_width : std::max(1.0F, ImGui::GetContentRegionAvail().x);
    ImGui::PushID(id);
    const bool activated = ImGui::InvisibleButton(
        "##asset-row", ImVec2(width, row_height));
    const bool hovered = ImGui::IsItemHovered();
    const bool double_clicked =
        hovered &&
        ImGui::IsMouseDoubleClicked(
            ImGuiMouseButton_Left);
    const bool focused = ImGui::IsItemFocused();
    const ImVec2 minimum = ImGui::GetItemRectMin();
    const ImVec2 maximum = ImGui::GetItemRectMax();
    ImGui::PopID();

    ImDrawList& draw_list = *ImGui::GetWindowDrawList();
    if (tile_width > 0) {
        const ImVec4 fill = selected ? (desktop_ ? desktop::accent : surface_active()) : hovered ? (desktop_ ? ImGui::GetStyleColorVec4(ImGuiCol_HeaderHovered) : surface_hovered()) : (desktop_ ? desktop::panel : surface_panel());
        draw_list.AddRectFilled(minimum, maximum, packed(fill), desktop_ ? 0.F : 5.F);
        draw_list.AddRect(minimum, maximum, packed(selected || focused ? (desktop_ ? desktop::blue : mint()) : (desktop_ ? desktop::edge : divider())), desktop_ ? 0.F : 5.F);
        const float size = compact_ ? 23.0F : 30.0F;
        const float center = minimum.x + width * 0.5F;
        const ImVec4 accent = selected || icon == EditorIcon::folder ? (desktop_ ? desktop::blue : mint()) :
            icon == EditorIcon::material ? lavender() : sky();
        draw_list.PushClipRect(add(minimum, 4, 0), add(maximum, -4, 0), true);
        if (preview != ImTextureID{}) {
            const float radius = std::max(1.0F, (row_height - ImGui::GetTextLineHeight() - 9) * 0.5F);
            draw_list.AddImage(preview, {center - radius, minimum.y + 2},
                               {center + radius, minimum.y + 2 + radius * 2}, uv_min, uv_max);
        } else {
            draw_icon(draw_list, icon, ImVec2(center - size * 0.5F, minimum.y + 10), size, packed(accent));
        }
        const ImVec2 text = ImGui::CalcTextSize(label);
        draw_list.AddText(ImVec2(std::max(minimum.x + 5, center - text.x * 0.5F),
            maximum.y - text.y - 7), packed(selected && !desktop_ ? mint() : paper()), label);
        draw_list.PopClipRect();
        if (hovered) ImGui::SetTooltip("%s (%s)", label, type_label);
        return {activated || double_clicked, double_clicked};
    }
    if (selected || hovered) {
        draw_list.AddRectFilled(
            minimum,
            maximum,
            packed(
                selected
                    ? (desktop_ ? desktop::accent : surface_active())
                    : with_alpha((desktop_ ? desktop::panel : surface_panel()), 0.68F)),
            desktop_ ? 0.F : 4.F);
    }
    if (selected) {
        draw_list.AddRectFilled(
            minimum,
            ImVec2(minimum.x + 2.0F, maximum.y),
            packed((desktop_ ? desktop::blue : mint())),
            2.0F);
    }
    if (focused && ImGui::GetIO().NavVisible) {
        draw_list.AddRect(
            minimum,
            maximum,
            packed(sky(), 0.78F),
            desktop_ ? 0.F : 4.F);
    }
    const ImVec4 icon_color =
        selected ? (desktop_ ? desktop::blue : mint()) : icon == EditorIcon::folder
        ? mist()
        : icon == EditorIcon::material
        ? lavender()
        : icon == EditorIcon::model
        ? (desktop_ ? desktop::blue : mint())
        : sky();
    draw_icon(
        draw_list,
        icon,
        add(minimum, 9.0F, 7.0F),
        17.0F,
        packed(icon_color),
        1.6F);
    const ImVec2 label_minimum = add(minimum, 35.0F, 6.0F);
    const ImVec2 type_size = ImGui::CalcTextSize(type_label);
    const float type_minimum_x =
        maximum.x - type_size.x - 9.0F;
    const float label_maximum_x =
        std::max(label_minimum.x, type_minimum_x - 8.0F);
    draw_list.PushClipRect(
        ImVec2(label_minimum.x, minimum.y),
        ImVec2(label_maximum_x, maximum.y),
        true);
    draw_list.AddText(
        label_minimum,
        packed(selected && !desktop_ ? mint() : paper()),
        label);
    draw_list.PopClipRect();
    draw_list.AddText(
        ImVec2(
            type_minimum_x,
            minimum.y + 6.0F),
        packed(mist()),
        type_label);
    if (hovered &&
        ImGui::CalcTextSize(label).x >
            label_maximum_x - label_minimum.x) {
        ImGui::SetTooltip("%s", label);
    }
    return EditorAssetRowResult{
        .activated = activated || double_clicked,
        .double_clicked = double_clicked,
    };
}

bool EditorUiKit::begin_property_grid(
    const char* const id) const {
    const ImGuiTableFlags flags =
        ImGuiTableFlags_SizingStretchProp |
        ImGuiTableFlags_NoSavedSettings |
        ImGuiTableFlags_PadOuterX |
        ImGuiTableFlags_BordersInnerH;
    if (!ImGui::BeginTable(id, 2, flags)) {
        return false;
    }
    ImGui::TableSetupColumn(
        "Property",
        ImGuiTableColumnFlags_WidthFixed,
        std::clamp(ImGui::GetContentRegionAvail().x * 0.26F, 64.0F, 108.0F));
    ImGui::TableSetupColumn(
        "Value",
        ImGuiTableColumnFlags_WidthStretch);
    return true;
}

void EditorUiKit::property_row(
    const char* const label) const {
    ImGui::TableNextRow(ImGuiTableRowFlags_None, ImGui::GetFrameHeight() + 4.0F);
    static_cast<void>(ImGui::TableSetColumnIndex(0));
    ImGui::AlignTextToFramePadding();
    if (desktop_) {
        const float gap = ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize(label).x - 3.F;
        if (gap > 0) ImGui::SetCursorPosX(ImGui::GetCursorPosX() + gap);
        ImGui::TextUnformatted(label);
    } else ImGui::TextColored(mist(), "%s", label);
    static_cast<void>(ImGui::TableSetColumnIndex(1));
    ImGui::SetNextItemWidth(-1.0F);
}

void EditorUiKit::end_property_grid() const {
    ImGui::EndTable();
}

bool EditorUiKit::drag_vec3(
    const char* const id,
    const char* const label,
    float* const values,
    const float speed,
    const float reset_value,
    const float minimum,
    const float maximum) const {
    property_row(label);
    ImGui::PushID(id);

    const float available = ImGui::GetContentRegionAvail().x;
    const float outer_spacing = ImGui::GetStyle().ItemSpacing.x;
    const float inner_spacing = 2.0F;
    const float label_width = 18.0F;
    const float group_width =
        std::max(
            (available - outer_spacing * 2.0F) / 3.0F,
            34.0F);
    const float field_width =
        std::max(
            group_width - label_width - inner_spacing,
            16.0F);
    constexpr std::array<const char*, 3U> axis_labels{
        "X", "Y", "Z"};
    constexpr std::array<EditorTone, 3U> axis_tones{
        EditorTone::danger,
        EditorTone::success,
        EditorTone::info,
    };

    bool changed = false;
    for (std::size_t axis = 0U; axis < axis_labels.size(); ++axis) {
        ImGui::PushID(static_cast<int>(axis));
        const ImVec4 accent = color(axis_tones[axis]);
        ImGui::PushStyleColor(
            ImGuiCol_Button,
            surface_canvas());
        ImGui::PushStyleColor(
            ImGuiCol_ButtonHovered,
            with_alpha(accent, 0.42F));
        ImGui::PushStyleColor(
            ImGuiCol_ButtonActive,
            with_alpha(accent, 0.58F));
        ImGui::PushStyleColor(ImGuiCol_Text, accent);
        if (ImGui::Button(
                axis_labels[axis],
                ImVec2(label_width, 0.0F))) {
            if (values[axis] != reset_value) {
                values[axis] = reset_value;
                changed = true;
            }
        }
        ImGui::PopStyleColor(4);
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip(
                "Reset %s to %.2f",
                axis_labels[axis],
                static_cast<double>(reset_value));
        }
        ImGui::SameLine(0.0F, inner_spacing);
        ImGui::SetNextItemWidth(field_width);
        changed |= ImGui::DragFloat(
            "##value",
            &values[axis],
            speed,
            minimum,
            maximum,
            "%.2f");
        ImGui::PopID();
        if (axis + 1U < axis_labels.size()) {
            ImGui::SameLine(0.0F, outer_spacing);
        }
    }
    ImGui::PopID();
    return changed;
}

void EditorUiKit::metric_card(
    const char* const id,
    const char* const label,
    const char* const value,
    const EditorTone tone) const {
    const float width = ImGui::GetContentRegionAvail().x;
    if (desktop_) {
        ImGui::TextDisabled("%s", label);
        ImGui::TextColored(color(tone), "%s", value);
        return;
    }
    constexpr float height = 57.0F;
    ImGui::PushID(id);
    ImGui::Dummy(ImVec2(width, height));
    const ImVec2 minimum = ImGui::GetItemRectMin();
    const ImVec2 maximum = ImGui::GetItemRectMax();
    ImGui::PopID();

    const ImVec4 accent = color(tone);
    ImDrawList& draw_list = *ImGui::GetWindowDrawList();
    draw_list.AddRectFilled(
        minimum,
        maximum,
        packed(surface_panel()),
        5.0F);
    draw_list.AddRect(
        minimum,
        maximum,
        packed(divider()),
        5.0F);
    draw_list.AddRectFilled(
        minimum,
        ImVec2(minimum.x + 3.0F, maximum.y),
        packed(accent),
        5.0F);
    draw_list.AddText(
        add(minimum, 11.0F, 7.0F),
        packed(mist()),
        label);
    ImFont* const font =
        body_font_ != nullptr ? body_font_ : ImGui::GetFont();
    draw_list.AddText(
        font,
        18.0F,
        add(minimum, 11.0F, 27.0F),
        packed(accent),
        value);
}

void EditorUiKit::viewport_badge(
    const ImVec2 position,
    const char* const text,
    const EditorTone tone) const {
    const ImVec2 text_size = ImGui::CalcTextSize(text);
    if (desktop_) {
        auto& d = *ImGui::GetWindowDrawList();
        const ImVec2 end{position.x + text_size.x + 14.F, position.y + text_size.y + 6.F};
        d.AddRectFilled(position, end, packed(with_alpha(desktop::canvas, .90F)));
        d.AddRectFilled(position, {position.x+2.F, end.y}, packed(tone == EditorTone::neutral ? desktop::muted : color(tone)));
        d.AddText({position.x+7.F, position.y+3.F}, ImGui::GetColorU32(ImGuiCol_Text), text);
        return;
    }
    const ImVec2 maximum(
        position.x + text_size.x + 29.0F,
        position.y + std::max(24.0F, text_size.y + 6.0F));
    const ImVec4 accent = color(tone);
    ImDrawList& draw_list = *ImGui::GetWindowDrawList();
    draw_list.AddRectFilled(
        position,
        maximum,
        packed(rgba(10, 15, 18, 224)),
        5.0F);
    draw_list.AddRect(
        position,
        maximum,
        packed(with_alpha(accent, 0.56F)),
        5.0F);
    draw_list.AddCircleFilled(
        ImVec2(position.x + 10.0F, position.y + 12.0F),
        3.0F,
        packed(accent));
    draw_list.AddText(
        ImVec2(position.x + 18.0F, position.y + 3.0F),
        packed(paper()),
        text);
}

ImVec4 EditorUiKit::color(
    const EditorTone tone) noexcept {
    switch (tone) {
    case EditorTone::neutral: return mist();
    case EditorTone::primary: return mint();
    case EditorTone::info: return sky();
    case EditorTone::success: return success();
    case EditorTone::warning: return tangerine();
    case EditorTone::danger: return danger();
    case EditorTone::purple: return lavender();
    }
    return paper();
}

ImVec4 EditorUiKit::text_color() noexcept {
    return paper();
}

ImVec4 EditorUiKit::muted_text_color() noexcept {
    return mist();
}

ImVec4 EditorUiKit::border_color() noexcept {
    return divider();
}

void EditorUiKit::draw_icon(
    ImDrawList& draw_list,
    const EditorIcon icon,
    const ImVec2 minimum,
    const float size,
    const ImU32 color_value,
    const float thickness) {
    const float left = minimum.x;
    const float top = minimum.y;
    const float right = left + size;
    const float bottom = top + size;
    const float center_x = left + size * 0.5F;
    const float center_y = top + size * 0.5F;
    const float unit = size / 16.0F;

    switch (icon) {
    case EditorIcon::brand: {
        // The folded n and its cut edge use the same silhouette at every DPI.
        const auto p = [&](float x, float y) { return add(minimum, x * unit, y * unit); };
        draw_list.AddQuadFilled(p(1, 5), p(5, 5), p(5, 13), p(1, 15), color_value);
        draw_list.AddQuadFilled(p(1, 5), p(5, 1), p(11, 1), p(11, 5), color_value);
        draw_list.AddTriangleFilled(p(11, 1), p(15, 5), p(11, 5), color_value);
        draw_list.AddQuadFilled(p(11, 5), p(15, 5), p(15, 15), p(11, 15), color_value);
        draw_list.AddLine(p(1.5F, 14.5F), p(5, 12.75F), packed(tangerine()), 1.5F * unit);
        break;
    }
    case EditorIcon::move:
    case EditorIcon::scale:
    case EditorIcon::grid:
    case EditorIcon::list:
    case EditorIcon::options: {
        const auto line = [&](float x, float y, float u, float v) {
            draw_list.AddLine(add(minimum, unit*x, unit*y), add(minimum, unit*u, unit*v), color_value, thickness);
        };
        if (icon == EditorIcon::move) {
            line(1,8,15,8); line(8,1,8,15);
            for (float sign : {-1.0F, 1.0F}) {
                line(8+7*sign,8,8+5*sign,6); line(8+7*sign,8,8+5*sign,10);
                line(8,8+7*sign,6,8+5*sign); line(8,8+7*sign,10,8+5*sign);
            }
        } else if (icon == EditorIcon::scale) {
            line(2,14,14,2); line(8,2,14,2); line(14,2,14,8); line(2,8,2,14); line(2,14,8,14);
        } else if (icon == EditorIcon::grid) {
            for (float x : {1.0F, 9.0F}) for (float y : {1.0F, 9.0F})
                draw_list.AddRect(add(minimum,x*unit,y*unit),add(minimum,(x+5)*unit,(y+5)*unit),color_value,1.0F);
        } else if (icon == EditorIcon::list) {
            for (float y : {3.0F, 8.0F, 13.0F}) line(2,y,14,y);
        } else {
            for (float x : {3.0F, 8.0F, 13.0F})
                draw_list.AddCircleFilled(add(minimum,x*unit,8*unit),1.35F*unit,color_value);
        }
        break;
    }
    case EditorIcon::rotate:
        draw_icon(draw_list, EditorIcon::refresh, minimum, size, color_value, thickness);
        break;
    case EditorIcon::cube: {
        const ImVec2 top_point(center_x, top + 1.0F * unit);
        const ImVec2 left_point(left + 2.0F * unit, top + 5.0F * unit);
        const ImVec2 center_point(center_x, top + 9.0F * unit);
        const ImVec2 right_point(right - 2.0F * unit, top + 5.0F * unit);
        const ImVec2 bottom_point(center_x, bottom - 1.0F * unit);
        draw_list.AddLine(
            top_point, left_point, color_value, thickness);
        draw_list.AddLine(
            left_point, center_point, color_value, thickness);
        draw_list.AddLine(
            center_point, right_point, color_value, thickness);
        draw_list.AddLine(
            right_point, top_point, color_value, thickness);
        draw_list.AddLine(
            center_point, bottom_point, color_value, thickness);
        draw_list.AddLine(
            left_point, bottom_point, color_value, thickness);
        draw_list.AddLine(
            right_point, bottom_point, color_value, thickness);
        draw_list.AddLine(
            top_point, center_point, color_value, thickness);
        break;
    }
    case EditorIcon::play:
    case EditorIcon::resume:
        draw_list.AddTriangleFilled(
            ImVec2(left + 4.0F * unit, top + 2.0F * unit),
            ImVec2(right - 2.0F * unit, center_y),
            ImVec2(left + 4.0F * unit, bottom - 2.0F * unit),
            color_value);
        break;
    case EditorIcon::stop:
        draw_list.AddRectFilled(
            ImVec2(left + 3.0F * unit, top + 3.0F * unit),
            ImVec2(right - 3.0F * unit, bottom - 3.0F * unit),
            color_value,
            1.5F * unit);
        break;
    case EditorIcon::pause:
        draw_list.AddRectFilled(
            ImVec2(left + 3.0F * unit, top + 2.5F * unit),
            ImVec2(left + 6.5F * unit, bottom - 2.5F * unit),
            color_value,
            unit);
        draw_list.AddRectFilled(
            ImVec2(left + 9.5F * unit, top + 2.5F * unit),
            ImVec2(right - 3.0F * unit, bottom - 2.5F * unit),
            color_value,
            unit);
        break;
    case EditorIcon::external_window:
        draw_list.AddRect(
            ImVec2(left + 2.0F * unit, top + 5.0F * unit),
            ImVec2(right - 5.0F * unit, bottom - 2.0F * unit),
            color_value,
            unit,
            0,
            thickness);
        draw_list.AddLine(
            ImVec2(left + 7.0F * unit, top + 2.0F * unit),
            ImVec2(right - 2.0F * unit, top + 2.0F * unit),
            color_value,
            thickness);
        draw_list.AddLine(
            ImVec2(right - 2.0F * unit, top + 2.0F * unit),
            ImVec2(right - 2.0F * unit, top + 7.0F * unit),
            color_value,
            thickness);
        draw_list.AddLine(
            ImVec2(right - 2.0F * unit, top + 2.0F * unit),
            ImVec2(left + 7.0F * unit, top + 9.0F * unit),
            color_value,
            thickness);
        break;
    case EditorIcon::search:
        draw_list.AddCircle(
            ImVec2(left + 6.5F * unit, top + 6.5F * unit),
            4.0F * unit,
            color_value,
            16,
            thickness);
        draw_list.AddLine(
            ImVec2(left + 9.5F * unit, top + 9.5F * unit),
            ImVec2(right - 2.0F * unit, bottom - 2.0F * unit),
            color_value,
            thickness);
        break;
    case EditorIcon::folder:
        draw_list.AddRect(
            ImVec2(left + 1.5F * unit, top + 5.0F * unit),
            ImVec2(right - 1.5F * unit, bottom - 2.0F * unit),
            color_value,
            2.0F * unit,
            0,
            thickness);
        draw_list.AddLine(
            ImVec2(left + 2.0F * unit, top + 5.0F * unit),
            ImVec2(left + 5.0F * unit, top + 2.5F * unit),
            color_value,
            thickness);
        draw_list.AddLine(
            ImVec2(left + 5.0F * unit, top + 2.5F * unit),
            ImVec2(left + 9.0F * unit, top + 2.5F * unit),
            color_value,
            thickness);
        draw_list.AddLine(
            ImVec2(left + 9.0F * unit, top + 2.5F * unit),
            ImVec2(left + 11.0F * unit, top + 5.0F * unit),
            color_value,
            thickness);
        break;
    case EditorIcon::model:
        draw_icon(
            draw_list,
            EditorIcon::cube,
            minimum,
            size,
            color_value,
            thickness);
        draw_list.AddCircleFilled(
            ImVec2(right - 2.5F * unit, bottom - 2.5F * unit),
            1.6F * unit,
            color_value);
        break;
    case EditorIcon::ground:
        draw_list.AddLine(
            ImVec2(left + unit, center_y),
            ImVec2(right - unit, center_y),
            color_value,
            thickness);
        draw_list.AddLine(
            ImVec2(left + 3.0F * unit, center_y),
            ImVec2(left + 6.0F * unit, bottom - 2.0F * unit),
            color_value,
            thickness);
        draw_list.AddLine(
            ImVec2(right - 3.0F * unit, center_y),
            ImVec2(right - 6.0F * unit, bottom - 2.0F * unit),
            color_value,
            thickness);
        break;
    case EditorIcon::terrain:
        draw_list.AddPolyline(
            std::array<ImVec2, 4U>{
                ImVec2(left + unit, bottom - 2.0F * unit),
                ImVec2(left + 5.0F * unit, top + 5.0F * unit),
                ImVec2(left + 8.0F * unit, top + 9.0F * unit),
                ImVec2(right - unit, top + 3.0F * unit),
            }.data(),
            4,
            color_value,
            0,
            thickness);
        break;
    case EditorIcon::camera:
        draw_list.AddRect(
            ImVec2(left + 1.5F * unit, top + 4.0F * unit),
            ImVec2(right - 4.0F * unit, bottom - 3.0F * unit),
            color_value,
            2.0F * unit,
            0,
            thickness);
        draw_list.AddTriangleFilled(
            ImVec2(right - 4.0F * unit, top + 6.0F * unit),
            ImVec2(right - 1.0F * unit, top + 4.0F * unit),
            ImVec2(right - 1.0F * unit, bottom - 3.0F * unit),
            color_value);
        draw_list.AddCircle(
            ImVec2(left + 6.5F * unit, center_y),
            2.3F * unit,
            color_value,
            12,
            thickness);
        break;
    case EditorIcon::light:
        draw_list.AddCircle(
            ImVec2(center_x, center_y),
            3.0F * unit,
            color_value,
            16,
            thickness);
        for (int ray = 0; ray < 8; ++ray) {
            const float angle =
                static_cast<float>(ray) *
                3.14159265F * 0.25F;
            const ImVec2 inner(
                center_x + std::cos(angle) * 5.0F * unit,
                center_y + std::sin(angle) * 5.0F * unit);
            const ImVec2 outer(
                center_x + std::cos(angle) * 7.0F * unit,
                center_y + std::sin(angle) * 7.0F * unit);
            draw_list.AddLine(
                inner, outer, color_value, thickness);
        }
        break;
    case EditorIcon::environment:
        draw_list.AddCircle(
            ImVec2(center_x, center_y),
            6.0F * unit,
            color_value,
            20,
            thickness);
        draw_list.AddEllipse(
            ImVec2(center_x, center_y),
            ImVec2(3.0F * unit, 6.0F * unit),
            color_value,
            0.0F,
            20,
            thickness);
        draw_list.AddLine(
            ImVec2(left + 2.0F * unit, center_y),
            ImVec2(right - 2.0F * unit, center_y),
            color_value,
            thickness);
        break;
    case EditorIcon::refresh:
    case EditorIcon::revert:
        draw_list.PathArcTo(
            ImVec2(center_x, center_y),
            5.5F * unit,
            -2.6F,
            2.3F,
            20);
        draw_list.PathStroke(color_value, 0, thickness);
        draw_list.AddTriangleFilled(
            ImVec2(right - 3.0F * unit, top + 4.0F * unit),
            ImVec2(right - 2.0F * unit, top + 9.0F * unit),
            ImVec2(right - 7.0F * unit, top + 7.0F * unit),
            color_value);
        break;
    case EditorIcon::import_asset:
        draw_list.AddLine(
            ImVec2(center_x, top + 1.5F * unit),
            ImVec2(center_x, top + 10.0F * unit),
            color_value,
            thickness);
        draw_list.AddTriangleFilled(
            ImVec2(center_x, top + 12.0F * unit),
            ImVec2(left + 4.0F * unit, top + 7.0F * unit),
            ImVec2(right - 4.0F * unit, top + 7.0F * unit),
            color_value);
        draw_list.AddLine(
            ImVec2(left + 2.0F * unit, bottom - 2.0F * unit),
            ImVec2(right - 2.0F * unit, bottom - 2.0F * unit),
            color_value,
            thickness);
        break;
    case EditorIcon::add:
        draw_list.AddLine(
            ImVec2(center_x, top + 3.0F * unit),
            ImVec2(center_x, bottom - 3.0F * unit),
            color_value,
            thickness);
        draw_list.AddLine(
            ImVec2(left + 3.0F * unit, center_y),
            ImVec2(right - 3.0F * unit, center_y),
            color_value,
            thickness);
        break;
    case EditorIcon::save:
        draw_list.AddRect(
            ImVec2(left + 2.0F * unit, top + 1.5F * unit),
            ImVec2(right - 2.0F * unit, bottom - 1.5F * unit),
            color_value,
            1.5F * unit,
            0,
            thickness);
        draw_list.AddRect(
            ImVec2(left + 5.0F * unit, top + 2.0F * unit),
            ImVec2(right - 5.0F * unit, top + 6.0F * unit),
            color_value,
            0.0F,
            0,
            thickness);
        draw_list.AddRect(
            ImVec2(left + 5.0F * unit, top + 9.0F * unit),
            ImVec2(right - 5.0F * unit, bottom - 2.0F * unit),
            color_value,
            unit,
            0,
            thickness);
        break;
    case EditorIcon::renderer:
        draw_list.AddCircle(
            ImVec2(center_x, center_y + 1.0F * unit),
            6.0F * unit,
            color_value,
            20,
            thickness);
        draw_list.AddLine(
            ImVec2(center_x, center_y + 1.0F * unit),
            ImVec2(
                center_x + 3.8F * unit,
                center_y - 2.5F * unit),
            color_value,
            thickness);
        draw_list.AddCircleFilled(
            ImVec2(center_x, center_y + 1.0F * unit),
            1.4F * unit,
            color_value);
        break;
    case EditorIcon::material:
        draw_list.AddCircle(
            ImVec2(center_x, center_y),
            6.0F * unit,
            color_value,
            20,
            thickness);
        draw_list.AddCircleFilled(
            ImVec2(center_x - 2.0F * unit, center_y - 2.0F * unit),
            1.2F * unit,
            color_value);
        draw_list.AddLine(
            ImVec2(center_x, center_y),
            ImVec2(right - 2.0F * unit, bottom - 2.0F * unit),
            color_value,
            thickness);
        break;
    case EditorIcon::eye:
        draw_list.AddBezierCubic(
            ImVec2(left + unit, center_y),
            ImVec2(left + 4.0F * unit, top + 2.0F * unit),
            ImVec2(right - 4.0F * unit, top + 2.0F * unit),
            ImVec2(right - unit, center_y),
            color_value,
            thickness);
        draw_list.AddBezierCubic(
            ImVec2(left + unit, center_y),
            ImVec2(left + 4.0F * unit, bottom - 2.0F * unit),
            ImVec2(right - 4.0F * unit, bottom - 2.0F * unit),
            ImVec2(right - unit, center_y),
            color_value,
            thickness);
        draw_list.AddCircleFilled(
            ImVec2(center_x, center_y),
            2.0F * unit,
            color_value);
        break;
    }
}

} // namespace ui_v1
} // namespace nane
