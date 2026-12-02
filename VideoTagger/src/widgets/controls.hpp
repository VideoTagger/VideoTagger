#pragma once
#include <string>
#include <functional>

#include <SDL.h>
#include <imgui.h>
#include <ui/icons.hpp>
#include <utils/timestamp.hpp>
#include <utils/vec.hpp>

namespace vt::widgets
{
	extern bool begin_button_dropdown(const char* label, ImVec2 button_size, bool enable_rounding = false, float popup_height = 0.0f);
	extern void end_button_dropdown();

	//TODO: min/max timestamp should be of type timestamp
	extern bool timestamp_control(const std::string& name, timestamp& timestamp, int64_t min_timestamp, int64_t max_timestamp, bool* was_activated, bool* was_released, bool fill_area = true);
	extern bool frame_dragger(int64_t& frame, bool& is_dragging);
	
	extern bool search_bar(const char* label, const char* hint, std::string& buffer, float width = 0.0f, bool enable_button = true, const std::string& icon = icons::search, ImGuiInputTextFlags flags = ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_EscapeClearsAll | ImGuiInputTextFlags_EnterReturnsTrue);

	extern ImVec2 calc_selectable_tile_size(ImVec2 tile_size);
	//TODO: Consider moving these parameters into a struct
	extern bool tile(
		const char* id, const std::string& label, ImVec2 tile_size, ImVec2 image_size, GLuint image,
		const std::function<void(const std::string& /*label*/)> context_menu = nullptr,
		const std::function<void(const std::string& /*label*/)> drag_drop = nullptr,
		std::function<void(ImDrawList& /*label*/, ImRect /*item rect*/, ImRect /*image rect*/)> custom_draw = nullptr,
		ImVec2 uv0 = { 0, 0 }, ImVec2 uv1 = { 1, 1 }, bool is_selected = false, const ImVec4& img_tint_color = { 1, 1, 1, 1 }
	);

	extern bool selection_area(ImVec2& start_pos, ImVec2& end_pos, ImGuiMouseButton mouse_button = ImGuiMouseButton_Left);

	extern void color_indicator(float thickness, uint32_t color, float height_scale = 1.f, float height = 0.f);
	extern void frame_color_indicator(float thickness, uint32_t color, float height_scale = 1.f, float height = 0.f);
	extern bool begin_collapsible(const std::string& id, const std::string& label, ImGuiTreeNodeFlags flags = 0, const char* icon = nullptr, const std::optional<ImVec4>& icon_color = std::nullopt, const std::function<void(void)>& on_dragdrop = nullptr, const std::optional<size_t>& index = std::nullopt);
	extern void end_collapsible();

	extern bool table_is_row_hovered();
	extern bool table_hovered_row_style();

	extern bool positon_control(utils::vec2<int>& pos, const utils::vec2<int>& min_size = utils::vec2<int>::min(), const utils::vec2<int>& max_size = utils::vec2<int>::max());
}
