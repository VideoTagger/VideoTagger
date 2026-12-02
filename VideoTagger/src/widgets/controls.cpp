#include "pch.hpp"
#include "controls.hpp"
#include <ui/icons.hpp>
#include <ui/widgets/common.hpp>
#include <ui/widgets/text_input.hpp>
#include "time_input.hpp"

namespace vt::widgets
{
	//Original Author: https://github.com/ocornut/imgui/issues/474#issuecomment-169480920
	//This is a modified version
	bool begin_button_dropdown(const char* label, ImVec2 button_size, bool enable_rounding, float popup_height)
	{
		ImGui::SameLine(0.f, 0.f);

		ImGuiWindow* window = ImGui::GetCurrentWindow();
		auto& g = *GImGui;
		const ImGuiStyle& style = g.Style;

		ImVec2 cursor_pos = ImGui::GetCursorPos();

		ImVec2 size(ImGui::CalcTextSize(icons::expand_less).x + style.FramePadding.x, button_size.y);

		bool is_popup_open = ImGui::IsPopupOpen(label);
		bool pressed;
		if (enable_rounding)
		{
			pressed = ui::rounded_button_ex(is_popup_open ? icons::expand_less : icons::expand_more, size, ui::button_rounding::right());
		}
		else
		{
			pressed = ui::button_square(is_popup_open ? icons::expand_less : icons::expand_more, size);
		}

		/*
		// Arrow
		ImVec2 center(window->Pos.x + cursor_pos.x + 10, window->Pos.y + cursor_pos.y + button_size.y / 2);
		float r = 5.f;
		//center.y -= r * 0.25f;

		ImVec2 a;
		ImVec2 b;
		ImVec2 c;

		if (!is_popup_open)
		{
			a = center + ImVec2(0, 1) * r;
			b = center + ImVec2(-0.866f, -0.5f) * r;
			c = center + ImVec2(0.866f, -0.5f) * r;
		}
		else
		{
			b = center + ImVec2(0, -1) * r;
			a = center + ImVec2(-0.866f, 0.5f) * r;
			c = center + ImVec2(0.866f, 0.5f) * r;
		}
		window->DrawList->AddTriangleFilled(a, b, c, ImGui::GetColorU32(ImGuiCol_Text));
		*/

		// Popup
		ImVec2 popup_pos;

		popup_pos.x = window->Pos.x + cursor_pos.x - button_size.x;
		popup_pos.y = window->Pos.y + cursor_pos.y + button_size.y;
		auto viewport = ImGui::GetWindowViewport();
		auto end_height = popup_pos.y + popup_height;
		if (popup_height != 0.0f and end_height > viewport->Size.y)
		{
			popup_pos.y = window->Pos.y + cursor_pos.y - popup_height;
		}
		ImGui::SetNextWindowPos(popup_pos);

		if (pressed)
		{
			ImGui::OpenPopup(label);
		}

		if (ImGui::BeginPopup(label))
		{
			ImGui::PushStyleColor(ImGuiCol_FrameBg, style.Colors[ImGuiCol_Button]);
			ImGui::PushStyleColor(ImGuiCol_WindowBg, style.Colors[ImGuiCol_Button]);
			ImGui::PushStyleColor(ImGuiCol_ChildBg, style.Colors[ImGuiCol_Button]);
			return true;
		}

		return false;
	}

	void end_button_dropdown()
	{
		ImGui::PopStyleColor(3);
		ImGui::EndPopup();
	}
	
	bool timestamp_control(const std::string& name, timestamp& timestamp, int64_t min_timestamp, int64_t max_timestamp, bool* was_activated, bool* was_released, bool fill_area)
	{
		bool result = false;
		auto cstr = name.c_str();
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{ 0, ImGui::GetStyle().ItemSpacing.y });
		if (ImGui::Button(cstr))
		{
			timestamp = vt::timestamp(std::chrono::nanoseconds{ min_timestamp });
			result = true;
		}
		ImGui::SameLine();
		if (fill_area) ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x);
		auto time_input_id = "##TimestampCtrlInput" + name;
		result |= widgets::time_input(time_input_id.c_str(), &timestamp, 1'000'000, min_timestamp, max_timestamp, default_time_format, ImGuiSliderFlags_AlwaysClamp);
		if (was_activated != nullptr) *was_activated = ImGui::IsItemActivated();
		if (was_released != nullptr) *was_released = ImGui::IsItemDeactivated();
		if (fill_area) ImGui::PopItemWidth();
		ImGui::PopStyleVar();
		auto ctx_name = ("##TimestampCtrlCtx" + name);
		if (ImGui::BeginPopupContextItem(ctx_name.c_str()))
		{
			if (ImGui::MenuItem("Set Min"))
			{
				timestamp = vt::timestamp(std::chrono::nanoseconds{ min_timestamp });
				result = true;
			}
			if (ImGui::MenuItem("Set Max"))
			{
				timestamp = vt::timestamp(std::chrono::nanoseconds{ max_timestamp });
				result = true;
			}
			ImGui::EndPopup();
		}
		return result;
	}

    bool frame_dragger(int64_t& frame, bool& is_dragging)
    {
		const auto& style = ImGui::GetStyle();
		bool result{};
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{ 0, style.ItemSpacing.y });

		if (is_dragging)
		{
			frame = (int64_t)(ImGui::GetIO().MouseDelta.x);
			if (frame != 0)
			{
				result = true;
			}
			ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);

			if (ImGui::IsMouseReleased(0))
			{
				is_dragging = false;
			}
		}

		ImGui::BeginDisabled(is_dragging and frame >= 0);
		if (is_dragging ? ui::icon_button_no_cursor(icons::chevron_left) : ui::icon_button(icons::chevron_left))
		{
			auto new_frame = frame - 1;
			if (frame != new_frame)
			{
				result = true;
			}
			frame = new_frame;
		}
		ImGui::EndDisabled();
		ImGui::SameLine();
		is_dragging ? ImGui::TextUnformatted(icons::bullet) : ImGui::TextDisabled("%s", icons::bullet);
	
		if (!is_dragging)
		{
			if (ImGui::IsItemClicked(0))
			{
				is_dragging = true;
			}
			else if (ImGui::IsItemHovered())
			{
				ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
			}
		}
		

		ImGui::SameLine();
		ImGui::BeginDisabled(is_dragging and frame <= 0);
		if (is_dragging ? ui::icon_button_no_cursor(icons::chevron_right) : ui::icon_button(icons::chevron_right))
		{
			auto new_frame = frame + 1;
			if (frame != new_frame)
			{
				result = true;
			}
			frame = new_frame;
		}
		ImGui::EndDisabled();
		ImGui::PopStyleVar();
		return result;
    }

	extern bool search_bar(const char* label, const char* hint, std::string& buffer, float width, bool enable_button, const std::string& icon, ImGuiInputTextFlags flags)
	{
		//TODO: Something here messes up with tooltip rounding, fix this
		bool empty = buffer.empty();
		bool result = !empty;
		if (width == 0)
		{
			width = ImGui::GetContentRegionAvail().x;
		}

		ImGui::PushID(label);
		float text_width = ImGui::GetTextLineHeight() + ImGui::GetStyle().FramePadding.x * 2;
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{});
		ImGui::BeginGroup();
		ui::text_input input(label, buffer, hint);
		input.set_flags(flags);
		input.set_width(width - text_width);

		if (input.render())
		{
			result = true;
			buffer = input.trimmed_input();
		}

		ImGui::SameLine();
		if (!enable_button or empty) ImGui::BeginDisabled();
		result |= ui::icon_button(icon.c_str(), { text_width, 0 });
		if (!enable_button or empty) ImGui::EndDisabled();
		ImGui::PopStyleVar();
		ImGui::EndGroup();
		ImGui::PopID();

		return result;
	}

	ImVec2 calc_selectable_tile_size(ImVec2 tile_size)
	{
		auto& style = ImGui::GetStyle();
		auto text_size = ImVec2{ 0, 2 * ImGui::GetTextLineHeight() };
		return tile_size + style.FramePadding + text_size;
	}

	bool tile(
		const char* id, const std::string& label, ImVec2 tile_size, ImVec2 image_size, GLuint image,
		const std::function<void(const std::string&)> context_menu, const std::function<void(const std::string&)> drag_drop,
		std::function<void(ImDrawList&, ImRect, ImRect)> custom_draw, ImVec2 uv0, ImVec2 uv1, bool is_selected, const ImVec4& img_tint_color
	)
	{
		bool result{};
		ImVec2 image_tile_size = ImVec2{ tile_size.x, tile_size.x } * 0.9f;

		if (id == nullptr)
		{
			id = label.c_str();
		}

		auto& style = ImGui::GetStyle();
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{});
		auto imgui_tex = reinterpret_cast<ImTextureID>((uintptr_t)image);
		ImGui::PushID(id);
		auto text_size = ImVec2{ 0, 2 * ImGui::GetTextLineHeight() };
		auto selectable_size = tile_size + style.FramePadding + text_size;
		ImVec2 cpos = ImGui::GetCursorPos() + (selectable_size - image_size - text_size) / 2;
		
		ImGui::BeginGroup();
		
		//ImGui::PushStyleColor(ImGuiCol_Header, ImVec4{});
		//ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4{});
		//ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4{});
		ImGui::Selectable("##TileButton", &is_selected, ImGuiSelectableFlags_AllowOverlap | ImGuiSelectableFlags_AllowDoubleClick, selectable_size);
		//ImGui::PopStyleColor(3);

		bool is_hovered = ImGui::IsItemHovered();

		if (is_hovered and ImGui::IsMouseDoubleClicked(0))
		{
			result = true;
		}
		if (drag_drop != nullptr)
		{
			std::invoke(drag_drop, label);
		}
		auto char_size = ImGui::CalcTextSize("A");
		size_t max_chars = static_cast<size_t>(std::floor(text_size.y / char_size.y) * static_cast<size_t>(selectable_size.x / char_size.x));
		bool is_shortened = label.size() > max_chars;
		std::string short_label = is_shortened ? label.substr(0, max_chars) + "..." : label;

		if (is_shortened)
		{
			ui::tooltip(label);
		}

		if (context_menu != nullptr and ImGui::BeginPopupContextItem("##TileCtxMenu"))
		{
			std::invoke(context_menu, label);
			ImGui::EndPopup();
		}

		ImGui::SetCursorPos(std::exchange(cpos, ImGui::GetCursorPos()));
		ImGui::Image(imgui_tex, image_size, uv0, uv1, img_tint_color);
		ImRect image_rect = { ImGui::GetItemRectMin(), ImGui::GetItemRectMax() };
		ImGui::Dummy({ 0, (image_tile_size.y - image_size.y) / 2.f });
		//widgets::clipped_text(id, { tile_size.x, text_size.y });
		//TODO: Text clipping, change widgets::clipped_text into this
		if (ImGui::BeginTable("##TextContainer", 1, ImGuiTableFlags_NoSavedSettings, { selectable_size.x, 0 }, selectable_size.x))
		{
			ImGui::TableNextRow();
			ImGui::TableNextColumn();
			ImGui::TextWrapped("%s", short_label.c_str());
			ImGui::EndTable();
		}
		ImGui::EndGroup();

		ImGui::SetCursorPos(cpos);
		ImGui::PopID();
		ImGui::PopStyleVar();

		ImRect item_rect = { ImGui::GetItemRectMin(), ImGui::GetItemRectMax() };
		auto* draw_list = ImGui::GetWindowDrawList();

		////backkground
		//{
		//	auto rounding = style.FrameRounding;
		//	rounding = 3.f;

		//	auto background_color = ImGui::GetColorU32(is_hovered ? ImGuiCol_HeaderHovered : (is_selected ? ImGuiCol_HeaderActive : ImGuiCol_Header));
		//	if (!is_selected and !is_hovered)
		//	{
		//		background_color = 0;
		//	}

		//	draw_list->AddRectFilled(item_rect.Min, item_rect.Max, background_color, rounding);
		//	//bottom rect
		//	draw_list->AddRectFilled({ item_rect.Min.x, image_rect.Max.y }, item_rect.Max, ImGui::GetColorU32(ImGuiCol_Button), rounding, ImDrawFlags_RoundCornersBottom);
		//}

		if (custom_draw != nullptr)
		{
			draw_list->PushClipRect(item_rect.Min, item_rect.Max);
			custom_draw(*draw_list, item_rect, image_rect);
			draw_list->PopClipRect();
		}

		return result;
	}

	bool selection_area(ImVec2& start_pos, ImVec2& end_pos, ImGuiMouseButton mouse_button)
	{
		const auto& clip_rect = ImGui::GetCurrentWindow()->ClipRect;
		if (ImGui::IsMouseClicked(mouse_button))
		{
			start_pos = ImGui::GetMousePos();
		}
		
		bool valid
		{
			start_pos != end_pos and
			start_pos.x >= clip_rect.Min.x and start_pos.x <= clip_rect.Max.x and
			start_pos.y >= clip_rect.Min.y and start_pos.y <= clip_rect.Max.y
		};
		if (ImGui::IsMouseDown(mouse_button))
		{
			end_pos = ImGui::GetMousePos();
			end_pos.x = std::clamp(end_pos.x, clip_rect.Min.x, clip_rect.Max.x);
			end_pos.y = std::clamp(end_pos.y, clip_rect.Min.y, clip_rect.Max.y);

			if (valid)
			{
				ImDrawList* draw_list = ImGui::GetForegroundDrawList(); //ImGui::GetWindowDrawList();
				draw_list->AddRect(start_pos, end_pos, ImGui::GetColorU32(IM_COL32(0, 130, 216, 255)));   // Border
				draw_list->AddRectFilled(start_pos, end_pos, ImGui::GetColorU32(IM_COL32(0, 130, 216, 50)));    // Background
			}
		}
		return ImGui::IsMouseReleased(mouse_button) and valid;
	}

    void color_indicator(float thickness, uint32_t color, float height_scale, float height)
    {
		auto& style = ImGui::GetStyle();
		float line_height = (height == 0 ? ImGui::GetTextLineHeight() : height);
		float sz = line_height;
		float scaled_sz = line_height * height_scale;
		auto* window = ImGui::GetCurrentWindow();
		float y_offset = std::max(0.f, (sz - scaled_sz) * 0.5f) - style.FramePadding.y * 0.5f;
		auto cpos = window->DC.CursorPos;
		ImRect rect{ cpos, cpos + ImVec2{ thickness, scaled_sz } };
		rect.Min.y += y_offset;
		rect.Max.y += y_offset;

		ImGui::Dummy(ImVec2{ std::max(0.f, rect.GetWidth() - style.ItemSpacing.x), rect.GetHeight()});
		ImGui::RenderFrame(rect.Min, rect.Max, color, false, style.FrameRounding);
    }

	void frame_color_indicator(float thickness, uint32_t color, float height_scale, float height)
	{
		auto& style = ImGui::GetStyle();
		float line_height = (height == 0 ? ImGui::GetFrameHeight() : height);
		float sz = line_height;
		float scaled_sz = line_height * height_scale;
		auto* window = ImGui::GetCurrentWindow();
		float y_offset = std::max(0.f, (sz - scaled_sz) * 0.5f);
		auto cpos = window->DC.CursorPos;
		ImRect rect{ cpos, cpos + ImVec2{ thickness, scaled_sz } };
		rect.Min.y += y_offset;
		rect.Max.y += y_offset;

		ImGui::Dummy(ImVec2{ std::max(0.f, rect.GetWidth() - style.ItemSpacing.x), rect.GetHeight() });
		ImGui::RenderFrame(rect.Min, rect.Max, color, false, style.FrameRounding);
	}

	bool begin_collapsible(const std::string& id, const std::string& label, ImGuiTreeNodeFlags flags, const char* icon, const std::optional<ImVec4>& icon_color, const std::function<void(void)>& on_dragdrop, const std::optional<size_t>& index)
	{
		const auto& style = ImGui::GetStyle();
		flags |= ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_SpanFullWidth | ImGuiTreeNodeFlags_FramePadding | ImGuiTreeNodeFlags_ClipLabelForTrailingButton;
		std::optional<bool> open_state;

		ImGuiContext& g = *GImGui;
		if (g.NextItemData.Flags & ImGuiNextItemDataFlags_HasOpen)
		{
			open_state = g.NextItemData.OpenVal;
		}

		ImGui::BeginGroup();
		if (icon != nullptr)
		{
			ImGui::SetCursorPosX(ImGui::GetCursorPosX() + style.ItemSpacing.x * 0.5f);
			ImGui::AlignTextToFramePadding();
			ImGui::TextColored(icon_color.has_value() ? icon_color.value() : style.Colors[ImGuiCol_Text], "%s", icon);
			ImGui::SameLine();
		}

		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{});
		ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 3.f);
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4{});
		if (open_state.has_value())
		{
			ImGui::SetNextItemOpen(open_state.value());
		}
		bool node_open = ImGui::TreeNodeEx(id.c_str(), flags);
		ImGui::PopStyleColor();
		ImGui::PopStyleVar(2);
		
		if (on_dragdrop != nullptr)
		{
			on_dragdrop();
		}

		auto suffix_icon = node_open ? icons::expand_less : icons::expand_more;

		ImGui::SameLine(ImGui::GetTreeNodeToLabelSpacing());
		ImGui::TextUnformatted(label.c_str());
		if (index.has_value())
		{
			ImGui::SameLine();
			ImGui::TextDisabled("[%zu]", index.value());
		}
		ImGui::SameLine(ImGui::GetContentRegionMax().x - style.ItemSpacing.x - ImGui::CalcTextSize(suffix_icon).x);
		ImGui::TextUnformatted(suffix_icon);
		ImGui::Unindent();
		ImGui::EndGroup();

		if (ImGui::IsItemHovered())
		{
			ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
		}

		/*if (node_open)
		{
			ImGui::SetCursorPosY(ImGui::GetCursorPosY() - style.ItemSpacing.y);
		}*/
		
		return node_open;
	}

	void end_collapsible()
	{
		ImGui::Indent();
		ImGui::TreePop();
	}

    bool table_is_row_hovered()
    {
        return ImGui::TableGetHoveredRow() == ImGui::TableGetRowIndex();
    }

    bool table_hovered_row_style()
	{
		bool row_hovered = table_is_row_hovered();
		if (row_hovered)
		{
			ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, ImGui::ColorConvertFloat4ToU32(ImGui::GetStyleColorVec4(ImGuiCol_TableRowBgAlt)));
		}
		return row_hovered;
	}

	bool positon_control(utils::vec2<int>& pos, const utils::vec2<int>& min_size, const utils::vec2<int>& max_size)
	{
		bool result{};
		const auto& style = ImGui::GetStyle();

		ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2{ style.ItemSpacing.x / 2, style.CellPadding.y });
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{});

		float line_height = GImGui->Font->FontSize + GImGui->Style.FramePadding.y * 2.0f;
		ImVec2 xysize = { line_height + 3.0f, line_height };

		ImGui::PushID(&pos);
		if (ImGui::BeginTable("##PositionControl", 2))
		{
			ImGui::TableNextColumn();
			if (ImGui::Button("X", xysize))
			{
				pos[0] = 0;
				result = true;
			}
			ImGui::SameLine();

			ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
			float x = (float)pos[0];
			if (ImGui::DragScalar("##x", ImGuiDataType_S32, &pos[0], 1.f, &min_size[0], &max_size[0], "%d", ImGuiSliderFlags_AlwaysClamp))
			{
				pos[0] = std::clamp(pos[0], min_size[0], max_size[0]);
				result = true;
			}

			ImGui::TableNextColumn();
			if (ImGui::Button("Y", xysize))
			{
				pos[1] = 0;
				result = true;
			}
			ImGui::SameLine();

			ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
			if (ImGui::DragScalar("##y", ImGuiDataType_S32, &pos[1], 1.f, &min_size[1], &max_size[1], "%d", ImGuiSliderFlags_AlwaysClamp))
			{
				pos[1] = std::clamp(pos[1], min_size[1], max_size[1]);
				result = true;
			}
			ImGui::EndTable();
		}
		ImGui::PopID();
		ImGui::PopStyleVar(2);
		return result;
	}
}
