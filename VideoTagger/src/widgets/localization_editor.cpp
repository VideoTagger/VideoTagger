#include "pch.hpp"
#include "localization_editor.hpp"
#include <ui/icons.hpp>
#include <ui/widgets/common.hpp>
#include "controls.hpp"

#include <core/app_context.hpp>
#include <utils/filesystem.hpp>

namespace vt::widgets
{
	localization_editor::localization_editor() : ui::window{ "Localization Editor", "localization-editor", "Localization Editor", ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse }, new_lang_popup_{ui::new_popup<ui::new_language_popup>()}, remove_lang_popup_{ui::new_popup<ui::remove_language_popup>()}
	{
		set_icon(icons::translate);
	}

	void localization_editor::on_display()
	{
		filter_.clear();
	}

	void localization_editor::on_render()
	{
		auto& langs = ctx_.lang_packs;
		const auto& style = ImGui::GetStyle();
		size_t lang_count = langs.size();

		static constexpr int table_flags = ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_BordersInner | ImGuiTableFlags_RowBg | ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_ScrollX | ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable;

		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{ 0.f, style.ItemSpacing.y });
		bool add_lang = ui::icon_button(icons::add);

		ui::tooltip("Add Language");
		ImGui::SameLine();
		if (ui::icon_button(icons::save))
		{
			for (auto& lang : langs)
			{
				if (!lang->is_dirty()) continue;
				lang->save(ctx_.lang_dir_filepath);
				lang->set_dirty(false);
			}
		}
		ui::tooltip("Save");
		ImGui::SameLine();
		if (ui::icon_button(icons::download))
		{
			utils::dialog_filters filters{ utils::dialog_filter{ "VideoTagger Lang Pack", lang_pack::extension } };

			auto input_files = utils::filesystem::get_files({}, filters);
			if (input_files)
			{
				for (const auto& file : input_files.paths)
				{
					auto lang = lang_pack::load_from_file(file);
					if (lang.has_value())
					{
						ctx_.insert_lang_pack(std::make_shared<lang_pack>(lang.value()));
					}
				}
			}
		}
		ui::tooltip("Import");
		ImGui::SameLine();
		if (ui::icon_button(icons::upload))
		{
			auto output_dir = utils::filesystem::get_folder();
			if (output_dir)
			{
				debug::log("Exporting languages to: {}", output_dir.path.u8string());
				for (const auto& lang : langs)
				{
					lang->save(output_dir.path);
				}
			}
		}
		ui::tooltip("Export");
		ImGui::SameLine();
		ImGui::BeginDisabled(lang_count <= 1);
		bool remove_lang = ui::icon_button(icons::delete_);
		ImGui::EndDisabled();
		if (lang_count > 1) ui::tooltip("Delete");
		ImGui::PopStyleVar();

		if (widgets::search_bar("##LangKeyFilter", ctx_.lang->get("filter_hint").c_str(), filter_, 0.f, true, icons::filter))
		{
			filter_ = utils::string::to_lowercase(utils::string::trim_whitespace(filter_));
		}

		if (lang_count > 0 and ImGui::BeginTable("##Languages", static_cast<int>(lang_count + 1), table_flags))
		{
			auto keys_ = filtered_keys(langs);

			ImGui::TableSetupColumn("Key", ImGuiTableColumnFlags_WidthFixed);
			for (const auto& lang : langs)
			{
				float max_width{};
				for (const auto& key : keys_)
				{
					auto width = ImGui::CalcTextSize(lang->get(key).c_str()).x;
					if (width > max_width)
					{
						max_width = width;
					}
				}
				ImGui::TableSetupColumn(lang->name().c_str(), 0, max_width);
			}

			ImGui::TableSetupScrollFreeze(1, 1);
			ImGui::TableHeadersRow();

			for (const auto& key : keys_)
			{
				ImGui::TableNextRow();
				ImGui::TableNextColumn();
				ImGui::TextDisabled("%s", key.c_str());

				for (auto& lang : langs)
				{
					ImGui::TableNextColumn();
					ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
					if (ImGui::InputTextWithHint(fmt::format("##Localization({}.{})", lang->name(), key).c_str(), "Empty", &lang->at(key)))
					{
						lang->set_dirty(true);
					}
				}
			}
			ImGui::EndTable();
		}

		new_lang_popup_->open_and_render(add_lang);
		remove_lang_popup_->open_and_render(remove_lang);
	}

	std::vector<std::string> localization_editor::keys(const std::vector<std::shared_ptr<lang_pack>>& langs) const
	{
		std::unordered_set<std::string> key_set;
		for (const auto& lang : langs)
		{
			auto lang_keys = lang->keys();
			key_set.insert(lang_keys.begin(), lang_keys.end());
		}
		std::vector<std::string> keys(key_set.begin(), key_set.end());
		std::sort(keys.begin(), keys.end());
		return keys;
	}

	std::vector<std::string> localization_editor::filtered_keys(const std::vector<std::shared_ptr<lang_pack>>& langs) const
	{
		auto all_keys = keys(langs);
		if (filter_.empty()) return all_keys;

		std::vector<std::string> filtered_keys;
		for (const auto& key : all_keys)
		{
			if (utils::string::to_lowercase(key).find(utils::string::to_lowercase(filter_)) != std::string::npos)
			{
				filtered_keys.push_back(key);
			}
		}
		return filtered_keys;
	}
}
