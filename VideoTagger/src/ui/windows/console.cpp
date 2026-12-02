#include "pch.hpp"
#include "console.hpp"
#include <ui/icons.hpp>
#include <ui/widgets/common.hpp>
#include <widgets/controls.hpp>
#include <core/debug.hpp>
#include <utils/string.hpp>
#include <core/app_context.hpp>
#include <events/scripts/script_start_event.hpp>
#include <events/console/console_add_entry_event.hpp>
#include <events/console/console_clear_event.hpp>

namespace vt::ui::windows
{
	console::console() : ui::window{ "Console", "console", "Console" }
	{
		set_icon(icons::terminal);
		ctx_.add_event_listener<script_start_event>([this](const script_start_event& event)
		{
			on_run_script();
		});
		ctx_.add_event_listener<console_add_entry_event>([this](const console_add_entry_event& event)
		{
			add_entry(event.flag(), event.message(), event.info());
		});
		ctx_.add_event_listener<console_clear_event>([this](const console_clear_event& event)
		{
			entries_.clear();
		});
		for (auto flag : { console::entry::flag_type::error, console::entry::flag_type::warn, console::entry::flag_type::info })
		{
			show_flags_[flag] = true;
		}
	}

	static uint32_t flag_color(console::entry::flag_type flag)
	{
		switch (flag)
		{
			case console::entry::flag_type::error: return ctx_.current_theme.get_rgba(theme_color::console_error);
			case console::entry::flag_type::warn: return ctx_.current_theme.get_rgba(theme_color::console_warning);
			default: return ctx_.current_theme.get_rgba(theme_color::console_info);
		}
	}

	static const char* flag_text(console::entry::flag_type flag)
	{
		switch (flag)
		{
			case console::entry::flag_type::error: return "error";
			case console::entry::flag_type::warn: return "warn";
			//case console::entry::flag_type::info: break;
			default: return "info";
		}
	}

	static const char* flag_icon(console::entry::flag_type flag)
	{
		switch (flag)
		{
			case console::entry::flag_type::error: return icons::error;
			case console::entry::flag_type::warn: return icons::warning;
			//case console::entry::flag_type::info: break;
			default: return icons::info;
		}
	}

	void console::on_display()
	{
		filter.clear();
	}

	void console::on_render()
	{
		const auto& style = ImGui::GetStyle();

		//ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2{});
		auto avail_width = ImGui::GetContentRegionAvail().x;

		std::unordered_map<console::entry::flag_type, size_t> flag_counts;

		std::vector<const entry*> filtered_entries;
		filtered_entries.reserve(entries_.size());
		for (const auto& entry : entries_)
		{
			if (!filter.empty() and (utils::string::to_lowercase(entry.message).find(filter) == std::string::npos and std::filesystem::relative(entry.info->path, scripts_path_).string().find(filter) == std::string::npos)) continue;

			if (show_flags_[entry.flag])
			{
				filtered_entries.push_back(&entry);
				++flag_counts[entry.flag];
			}
		}

		bool has_entries = !filtered_entries.empty();
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{});
		for (auto flag : { console::entry::flag_type::error, console::entry::flag_type::warn, console::entry::flag_type::info })
		{
			if (ui::icon_toggle_button(fmt::format("{}{}", flag_icon(flag), flag_counts[flag]), show_flags_[flag], {}, ImGui::ColorConvertU32ToFloat4(flag_color(flag))))
			{
				show_flags_[flag] = !show_flags_[flag];
			}
			auto flag_str = utils::string::to_titlecase(flag_text(flag));
			ui::tooltip(fmt::format("{}: {}", flag_str, show_flags_[flag] ? "On" : "Off"));

			ImGui::SameLine();
		}

		if (ui::icon_button(icons::delete_))
		{
			clear();
		}
		ui::tooltip("Clear");
		ImGui::SameLine();
		if (ui::icon_toggle_button(icons::delete_on_run, clear_on_run_))
		{
			clear_on_run_ = !clear_on_run_;
		}
		ui::tooltip(clear_on_run_ ? "Clear On Run: On" : "Clear On Run: Off");

		ImGui::PopStyleVar();
		ImGui::SameLine();
		ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
		ImGui::SameLine();

		if (widgets::search_bar("##ConsoleMessageFilter", ctx_.lang->get("filter_hint").c_str(), filter, 0.f, true, icons::filter))
		{
			filter = utils::string::to_lowercase(utils::string::trim_whitespace(filter));
		}

		ImGui::Separator();
		bool table_open = has_entries and ImGui::BeginTable("##ConsoleEntries", 3, ImGuiTableFlags_BordersInner | ImGuiTableFlags_Resizable | ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_ScrollY, { avail_width, 0.f });

		if (!has_entries)
		{
			auto avail = ImGui::GetContentRegionAvail();
			ui::centered_text("Nothing to display...", avail, ImVec2{ 0.f, ImGui::GetCursorPosY() });
		}

		if (table_open)
		{
			ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoResize, ImGui::CalcTextSize(icons::error).x);
			ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthStretch | ImGuiTableColumnFlags_NoDirectResize_, 0.25f);
			ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthStretch | ImGuiTableColumnFlags_NoDirectResize_, 0.70f);
			ImGui::TableSetColumnWidthAutoSingle(ImGui::GetCurrentTable(), 1);

			int i{};
			for (const auto& entry : filtered_entries)
			{
				ImGui::PushID(i++);
				ImGui::TableNextRow();
				bool is_hovered = widgets::table_hovered_row_style();
				if (!is_hovered)
				{
					ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, ImGui::ColorConvertFloat4ToU32(style.Colors[ImGuiCol_MenuBarBg]));
				}

				ImGui::TableNextColumn();
				//color_indicator(3.f, flag_color(entry->flag));
				//ImGui::SameLine(2 * style.ItemSpacing.x + 3.f);
				ImGui::AlignTextToFramePadding();
				ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(flag_color(entry->flag)), "%s", flag_icon(entry->flag));

				/*ImGui::SameLine();
				ImGui::AlignTextToFramePadding();
				ImGui::TextUnformatted(flag_text(entry.flag));*/

				ImGui::TableNextColumn();
				if (entry->info.has_value())
				{
					std::string path;
					bool exists = std::filesystem::exists(entry->info->path);
					if (entry->info->line > 0)
					{
						path = fmt::format("{}:{}", std::filesystem::relative(entry->info->path, scripts_path_).string(), entry->info->line);
					}
					else
					{
						path = fmt::format("{}", exists ? std::filesystem::relative(entry->info->path, scripts_path_).string() : entry->info->path.string());
					}
					auto abs_path = entry->info->path.string();
					ImGui::TextUnformatted(path.c_str());
					if (exists)
					{
						if (ImGui::IsItemHovered())
						{
							ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
						}
						if (ImGui::IsItemClicked(0))
						{
							SDL_SetClipboardText(abs_path.c_str());
						}
						ui::tooltip(abs_path);
					}
				}

				ImGui::TableNextColumn();
				ImGui::PushStyleColor(ImGuiCol_FrameBg, 0);
				ImGui::PushStyleColor(ImGuiCol_Text, style.Colors[ImGuiCol_TextDisabled]);
				ImGui::InputTextMultiline("##ConsoleEntryMessage", const_cast<std::string*>(&entry->message), ImVec2{ ImGui::GetContentRegionAvail().x, ImGui::CalcTextSize(entry->message.c_str()).y + 2 * style.FramePadding.y }, ImGuiInputTextFlags_ReadOnly);
				ImGui::PopStyleColor(2);
				if (ImGui::IsItemHovered())
				{
					ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, ImGui::ColorConvertFloat4ToU32(ImGui::GetStyleColorVec4(ImGuiCol_TableRowBgAlt)));
				}
				if (ImGui::BeginPopupContextItem("##ConsoleEntryMessageCtxMenu"))
				{
					if (ImGui::MenuItem("Copy"))
					{
						SDL_SetClipboardText(entry->message.c_str());
					}
					ImGui::EndPopup();
				}
				ImGui::PopID();
			}
			ImGui::EndTable();
		}
	}

	nlohmann::ordered_json console::serialize() const
	{
		nlohmann::ordered_json json;
		json["clear-on-run"] = clear_on_run_;
		return json;
	}

	void console::deserialize(const nlohmann::ordered_json& json)
	{
		if (json.contains("clear-on-run") and json["clear-on-run"].is_boolean())
		{
			clear_on_run_ = json["clear-on-run"].get<bool>();
		}
	}

	void console::on_run_script()
	{
		if (!clear_on_run_) return;

		clear();
	}

	void console::set_scripts_path(const std::filesystem::path& path)
	{
		scripts_path_ = path;
	}

	void console::add_entry(entry::flag_type flag, const std::string& message, const std::optional<entry::source_info>& info)
	{
		entries_.push_back({ flag, message, info });
	}

	void console::clear()
	{
		ctx_.dispatch_event<console_clear_event>(get_event_source());
	}
}
