#ifndef UNTURNED_MENU_H
#define UNTURNED_MENU_H

namespace unturned::overlay::menu {
    static int active_tab = 0;

    auto NavItem(const char *label, int index) -> void {
        bool selected = active_tab == index;

        ImGui::PushStyleColor(ImGuiCol_Button,
                              selected ? ImVec4(0.0f, 1.0f, 0.6f, 0.12f) : ImVec4(0.f, 0.f, 0.f, 0.f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.0f, 1.0f, 0.6f, 0.07f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.0f, 1.0f, 0.6f, 0.18f));
        ImGui::PushStyleColor(ImGuiCol_Text,
                              selected ? ImVec4(0.0f, 1.0f, 0.6f, 1.f) : ImVec4(0.6f, 0.6f, 0.6f, 1.f));
        ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.1f, 0.5f));

        if (ImGui::Button(label, ImVec2(118.f, 26.f)))
            active_tab = index;

        ImGui::PopStyleColor(4);
        ImGui::PopStyleVar();
    }

    auto NavGroup(const char *label) -> void {
        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.3f, 0.3f, 0.3f, 1.f));
        ImGui::SetCursorPosX(10.f);
        ImGui::TextUnformatted(label);
        ImGui::PopStyleColor();
        ImGui::Spacing();
    }

    auto Header(const char *label, float col_width) -> void {
        float text_width = ImGui::CalcTextSize(label).x;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (col_width - text_width) * 0.5f);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 1.0f, 0.6f, 0.65f));
        ImGui::TextUnformatted(label);
        ImGui::PopStyleColor();
        ImGui::Spacing();
    }

    auto MultiCombo(const char *label, const char **items, int *selected, int count, float width) -> void {
        int num_selected = 0;
        for (int i = 0; i < count; i++)
            if (selected[i]) num_selected++;

        char preview[64];
        if (num_selected == 0)
            snprintf(preview, sizeof(preview), xorstr_("None"));
        else if (num_selected == count)
            snprintf(preview, sizeof(preview), xorstr_("All"));
        else
            snprintf(preview, sizeof(preview), xorstr_("%d selected"), num_selected);

        ImGui::SetNextItemWidth(width);
        if (ImGui::BeginCombo(label, preview)) {
            for (int i = 0; i < count; i++) {
                bool is_selected = selected[i] != 0;
                if (ImGui::Checkbox(items[i], &is_selected))
                    selected[i] = is_selected ? 1 : 0;
            }
            ImGui::EndCombo();
        }
    }

    auto Combo(const char *label, const char **items, int *selected, int count, float width) -> void {
        ImGui::SetNextItemWidth(width);
        if (ImGui::BeginCombo(label, *selected >= 0 && *selected < count ? items[*selected] : "None")) {
            for (int i = 0; i < count; i++) {
                bool is_selected = (*selected == i);
                if (ImGui::Selectable(items[i], is_selected))
                    *selected = i;
                if (is_selected)
                    ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
    }

    auto DrawMenu() -> void {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 3.f);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(6.f, 5.f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(5.f, 3.f));

        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.07f, 0.07f, 0.07f, 0.98f));
        ImGui::PushStyleColor(ImGuiCol_TitleBg, ImVec4(0.05f, 0.05f, 0.05f, 1.f));
        ImGui::PushStyleColor(ImGuiCol_TitleBgActive, ImVec4(0.07f, 0.07f, 0.07f, 1.f));
        ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(0.0f, 1.0f, 0.6f, 1.f));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.14f, 0.14f, 0.14f, 1.f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.19f, 0.19f, 0.19f, 1.f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.23f, 0.23f, 0.23f, 1.f));
        ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImVec4(0.0f, 1.0f, 0.6f, 1.f));
        ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(0.0f, 0.8f, 0.5f, 1.f));
        ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.0f, 1.0f, 0.6f, 0.12f));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.0f, 1.0f, 0.6f, 0.2f));
        ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(0.15f, 0.15f, 0.15f, 1.f));
        ImGui::PushStyleColor(ImGuiCol_SeparatorHovered, ImVec4(0.0f, 1.0f, 0.6f, 0.4f));
        ImGui::PushStyleColor(ImGuiCol_SeparatorActive, ImVec4(0.0f, 1.0f, 0.6f, 1.f));
        ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.09f, 0.09f, 0.09f, 0.98f));

        ImGui::SetNextWindowSize(ImVec2(600.f, 400.f), ImGuiCond_Always);
        ImGui::Begin(xorstr_("##menu"), nullptr,
                     ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);
        ImGui::SetWindowFontScale(0.80f);

        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.05f, 0.05f, 0.05f, 1.f));
        ImGui::BeginChild(xorstr_("##titlebar"), ImVec2(0.f, 36.f), false, ImGuiWindowFlags_NoScrollbar);
        ImGui::SetCursorPos(ImVec2(14.f, 10.f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 1.0f, 0.6f, 1.f));
        ImGui::TextUnformatted(xorstr_("LEGEND"));
        ImGui::PopStyleColor();
        ImGui::SameLine(0.f, 6.f);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 1.f);
        ImGui::TextDisabled(xorstr_("v1.0"));
        ImGui::EndChild();
        ImGui::PopStyleColor();

        ImGui::Separator();

        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.05f, 0.05f, 0.05f, 1.f));
        ImGui::BeginChild(xorstr_("##sidebar"), ImVec2(120.f, 0.f), false, ImGuiWindowFlags_NoScrollbar);

        NavGroup(xorstr_("VISUALS"));
        NavItem(xorstr_("  Players"), 0);
        NavItem(xorstr_("  Zombies"), 1);
        NavItem(xorstr_("  Animals"), 2);
        NavItem(xorstr_("  Items"), 3);

        NavGroup(xorstr_("COMBAT"));
        NavItem(xorstr_("  Aimbot"), 4);

        NavGroup(xorstr_("MISCELLANEOUS"));
        NavItem(xorstr_("  Misc"), 5);

        ImVec2 p_min = ImGui::GetWindowPos();
        ImVec2 p_max = ImVec2(p_min.x + ImGui::GetWindowWidth(), p_min.y + ImGui::GetWindowHeight());
        ImGui::GetWindowDrawList()->AddLine(
            ImVec2(p_max.x - 1.f, p_min.y),
            ImVec2(p_max.x - 1.f, p_max.y),
            IM_COL32(30, 30, 30, 255), 1.f);

        ImGui::EndChild();
        ImGui::PopStyleColor();

        ImGui::SameLine(0.f, 0.f);
        ImGui::BeginChild(xorstr_("##content"), ImVec2(0.f, 0.f), false, ImGuiWindowFlags_NoScrollbar);
        ImGui::SetCursorPos(ImVec2(14.f, 10.f));

        // ── PLAYERS ──────────────────────────────────────────────────
        if (active_tab == 0) {
            const float col0 = 152.f, col1 = 192.f, col2 = 115.f;
            ImGui::Columns(3, xorstr_("pc"), false);
            ImGui::SetColumnWidth(0, col0);
            ImGui::SetColumnWidth(1, col1);
            ImGui::SetColumnWidth(2, col2);

            Header(xorstr_("BOXES"), col0);
            ImGui::Checkbox(xorstr_("Process Players"), &features::visuals::players::draw_players);
            ImGui::Checkbox(xorstr_("Box"), &features::visuals::players::box);
            ImGui::Checkbox(xorstr_("Corner Box"), &features::visuals::players::corner_box);
            ImGui::Checkbox(xorstr_("Follow Box"), &features::visuals::players::follow_box);
            ImGui::Checkbox(xorstr_("Filled Box"), &features::visuals::players::filled_box);
            ImGui::Checkbox(xorstr_("Chams"), &features::visuals::players::chams);
            if (features::visuals::players::chams) {
                int type_count = sizeof(features::visuals::players::material_names) /
                                 sizeof(features::visuals::players::material_names[0]);

                static int old_selection = -1;

                Combo(xorstr_("##types"), features::visuals::players::material_names,
                      &features::visuals::players::material_selection, type_count, col2 - 18.f);

                int current_selection = features::visuals::players::material_selection;

                if (old_selection != current_selection) {
                    std::uint64_t new_id = sdk::cache::mmat.Update(current_selection);
                    if (new_id) {
                        features::visuals::players::material_id = new_id;
                        old_selection = current_selection;
                    }
                }
            }
            ImGui::Spacing();
            ImGui::ColorEdit4(xorstr_("Box Color"), features::visuals::players::colors::box,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::Checkbox(xorstr_("View Angles"), &features::visuals::players::view_angles);
            ImGui::Spacing();
            ImGui::ColorEdit4(xorstr_("View Angle Color"), features::visuals::players::colors::view_angles,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::SliderFloat(xorstr_("Bounds Expansion"), &features::visuals::players::expansion, 0.0f, 3.0f);

            ImGui::NextColumn();

            Header(xorstr_("INFO"), col1);
            ImGui::Checkbox(xorstr_("Distance"), &features::visuals::players::distance);
            ImGui::ColorEdit4(xorstr_("Dist Color"), features::visuals::players::colors::distance,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::Checkbox(xorstr_("Username"), &features::visuals::players::username);
            ImGui::ColorEdit4(xorstr_("Name Color"), features::visuals::players::colors::username,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::Checkbox(xorstr_("Held Item"), &features::visuals::players::held_item);
            ImGui::ColorEdit4(xorstr_("Item Color"), features::visuals::players::colors::held_item,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::Checkbox(xorstr_("Health Bar"), &features::visuals::players::health_bar);

            ImGui::NextColumn();

            Header(xorstr_("FILTERS"), col2);
            ImGui::SetNextItemWidth(col2 - 18.f);
            ImGui::SliderFloat(xorstr_("##maxdist_p"), &features::visuals::players::max_distance,
                               50.f, 1000.f, xorstr_("%.0fm"));

            ImGui::Columns(1);
        }

        // ── ZOMBIES ───────────────────────────────────────────────────
        if (active_tab == 1) {
            const float col0 = 152.f, col1 = 192.f, col2 = 115.f;
            ImGui::Columns(3, xorstr_("zc"), false);
            ImGui::SetColumnWidth(0, col0);
            ImGui::SetColumnWidth(1, col1);
            ImGui::SetColumnWidth(2, col2);

            Header(xorstr_("BOXES"), col0);
            ImGui::Checkbox(xorstr_("Process Zombies"), &features::visuals::zombies::draw_zombies);
            ImGui::Checkbox(xorstr_("Box"), &features::visuals::zombies::box);
            ImGui::Checkbox(xorstr_("Corner Box"), &features::visuals::zombies::corner_box);
            ImGui::Checkbox(xorstr_("3D Box"), &features::visuals::zombies::box_3d);
            ImGui::Checkbox(xorstr_("Follow Box"), &features::visuals::zombies::follow_box);
            ImGui::Checkbox(xorstr_("Filled Box"), &features::visuals::zombies::filled_box);
            ImGui::Checkbox(xorstr_("Chams"), &features::visuals::zombies::chams);
            if (features::visuals::zombies::chams) {
                int type_count = sizeof(features::visuals::zombies::material_names) /
                                 sizeof(features::visuals::zombies::material_names[0]);


                Combo(xorstr_("##types"), features::visuals::zombies::material_names,
                      &features::visuals::zombies::material_selection, type_count, col2 - 18.f);
            }
            ImGui::Spacing();
            ImGui::ColorEdit4(xorstr_("Box Color"), features::visuals::zombies::colors::box,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::Checkbox(xorstr_("View Angles"), &features::visuals::zombies::view_angles);
            ImGui::Spacing();
            ImGui::ColorEdit4(xorstr_("View Angle Color"), features::visuals::zombies::colors::view_angles,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::SliderFloat(xorstr_("Bounds Expansion"), &features::visuals::zombies::expansion, 0.0f, 3.0f);

            ImGui::NextColumn();

            Header(xorstr_("INFO"), col1);
            ImGui::Checkbox(xorstr_("Distance"), &features::visuals::zombies::distance);
            if (features::visuals::zombies::distance)
                ImGui::ColorEdit4(xorstr_("Dist Color"), features::visuals::zombies::colors::distance,
                                  ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::Checkbox(xorstr_("Health Bar"), &features::visuals::zombies::health_bar);

            ImGui::NextColumn();

            Header(xorstr_("FILTERS"), col2);
            ImGui::SetNextItemWidth(col2 - 18.f);
            ImGui::SliderFloat(xorstr_("##maxdist_z"), &features::visuals::zombies::max_distance,
                               50.f, 1000.f, xorstr_("%.0fm"));

            ImGui::Columns(1);
        }

        // ── ANIMALS ───────────────────────────────────────────────────
        if (active_tab == 2) {
            const float col0 = 152.f, col1 = 192.f, col2 = 115.f;
            ImGui::Columns(3, xorstr_("anc"), false);
            ImGui::SetColumnWidth(0, col0);
            ImGui::SetColumnWidth(1, col1);
            ImGui::SetColumnWidth(2, col2);

            Header(xorstr_("BOXES"), col0);
            ImGui::Checkbox(xorstr_("Process Animals"), &features::visuals::animals::draw_animals);
            ImGui::Checkbox(xorstr_("Box"), &features::visuals::animals::box);
            ImGui::Checkbox(xorstr_("Corner Box"), &features::visuals::animals::corner_box);
            ImGui::Checkbox(xorstr_("Filled Box"), &features::visuals::animals::filled_box);
            ImGui::ColorEdit4(xorstr_("Box Color"), features::visuals::animals::colors::box,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::Checkbox(xorstr_("Chams"), &features::visuals::animals::chams);
            if (features::visuals::animals::chams) {
                int type_count = sizeof(features::visuals::animals::material_names) /
                                 sizeof(features::visuals::animals::material_names[0]);


                Combo(xorstr_("##types"), features::visuals::animals::material_names,
                      &features::visuals::animals::material_selection, type_count, col2 - 18.f);
            }

            ImGui::NextColumn();

            Header(xorstr_("INFO"), col1);
            ImGui::Checkbox(xorstr_("Distance"), &features::visuals::animals::distance);
            if (features::visuals::animals::distance)
                ImGui::ColorEdit4(xorstr_("Dist Color"), features::visuals::animals::colors::distance,
                                  ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::Checkbox(xorstr_("Name"), &features::visuals::animals::name);
            if (features::visuals::animals::name)
                ImGui::ColorEdit4(xorstr_("Name Color"), features::visuals::animals::colors::name,
                                  ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::Checkbox(xorstr_("Health Bar"), &features::visuals::animals::health_bar);

            ImGui::NextColumn();

            Header(xorstr_("FILTERS"), col2);
            ImGui::SetNextItemWidth(col2 - 18.f);
            ImGui::SliderFloat(xorstr_("##maxdist_an"), &features::visuals::animals::max_distance,
                               50.f, 1000.f, xorstr_("%.0fm"));

            ImGui::Columns(1);
        }

        // ── ITEMS ─────────────────────────────────────────────────────
        if (active_tab == 3) {
            const float col0 = 152.f, col1 = 152.f, col2 = 155.f;
            ImGui::Columns(3, xorstr_("ic"), false);
            ImGui::SetColumnWidth(0, col0);
            ImGui::SetColumnWidth(1, col1);
            ImGui::SetColumnWidth(2, col2);

            Header(xorstr_("TOGGLES"), col0);
            ImGui::Checkbox(xorstr_("Process Items"), &features::visuals::items::draw_items);
            ImGui::Checkbox(xorstr_("Name"), &features::visuals::items::name);
            ImGui::Checkbox(xorstr_("Distance"), &features::visuals::items::distance);
            ImGui::Checkbox(xorstr_("Durability"), &features::visuals::items::durability);
            ImGui::Checkbox(xorstr_("Amount"), &features::visuals::items::amount);
            ImGui::Checkbox(xorstr_("Rarity"), &features::visuals::items::rarity);
            ImGui::Checkbox(xorstr_("Type"), &features::visuals::items::type);
            ImGui::Spacing();
            ImGui::SetNextItemWidth(col0 - 18.f);
            ImGui::SliderFloat(xorstr_("##maxdist_i"), &features::visuals::items::max_distance,
                               50.f, 500.f, xorstr_("%.0fm"));

            ImGui::NextColumn();

            Header(xorstr_("COLORS"), col1);
            ImGui::ColorEdit4(xorstr_("Top Line"), features::visuals::items::colors::top_line,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::ColorEdit4(xorstr_("Bottom Line"), features::visuals::items::colors::bottom_line,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);

            ImGui::NextColumn();

            Header(xorstr_("FILTERS"), col2);

            int type_count = sizeof(features::visuals::items::item_types_str) /
                             sizeof(features::visuals::items::item_types_str[0]);

            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.55f, 0.55f, 1.f));
            ImGui::TextUnformatted(xorstr_("Types"));
            ImGui::PopStyleColor();
            MultiCombo(xorstr_("##types"), features::visuals::items::item_types_str,
                       features::visuals::items::item_types_selected, type_count, col2 - 18.f);

            ImGui::Columns(1);
        }

        // ── AIMBOT ────────────────────────────────────────────────────
        if (active_tab == 4) {
            const float col0 = 175.f, col1 = 152.f, col2 = 115.f;
            ImGui::Columns(3, xorstr_("ac"), false);
            ImGui::SetColumnWidth(0, col0);
            ImGui::SetColumnWidth(1, col1);
            ImGui::SetColumnWidth(2, col2);

            Header(xorstr_("SETTINGS"), col0);
            ImGui::Checkbox(xorstr_("Memory Aimbot"), &features::aimbot::memory);
            ImGui::Checkbox(xorstr_("PSilent TP"), &features::aimbot::psilent);
            ImGui::Checkbox(xorstr_("Bullet TP"), &features::aimbot::bullet_tp);
            ImGui::Checkbox(xorstr_("Target Zombies"), &features::aimbot::zombies);
            ImGui::Checkbox(xorstr_("Target Line"), &features::aimbot::target_line);
            ImGui::Checkbox(xorstr_("Target Text"), &features::aimbot::target_text);

            ImGui::NextColumn();

            Header(xorstr_("FOV"), col1);
            ImGui::Checkbox(xorstr_("FOV Circle"), &features::aimbot::fov_circle);
            if (features::aimbot::fov_circle) {
                ImGui::Spacing();
                ImGui::SetNextItemWidth(col1 - 18.f);
                ImGui::SliderFloat(xorstr_("##fovsize"), &features::aimbot::fov_size,
                                   10.f, 500.f, xorstr_("%.0fpx"));
            }

            ImGui::NextColumn();

            Header(xorstr_("FILTERS"), col2);
            ImGui::SetNextItemWidth(col2 - 18.f);
            ImGui::SliderFloat(xorstr_("##maxdist_ab"), &features::aimbot::max_distance,
                               50.f, 1000.f, xorstr_("%.0fm"));
            ImGui::Spacing();

            Header(xorstr_("COLORS"), col2);
            ImGui::ColorEdit4(xorstr_("Fov Circle"), features::aimbot::colors::fov_circle,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::ColorEdit4(xorstr_("Target Line"), features::aimbot::colors::target_line,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::ColorEdit4(xorstr_("Target Text"), features::aimbot::colors::target_text,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);

            ImGui::Columns(1);
        }

        // ── MISC ──────────────────────────────────────────────────────
        if (active_tab == 5) {
            const float col0 = 152.f, col1 = 155.f, col2 = 152.f;
            ImGui::Columns(3, xorstr_("mc"), false);
            ImGui::SetColumnWidth(0, col0);
            ImGui::SetColumnWidth(1, col1);
            ImGui::SetColumnWidth(2, col2);

            Header(xorstr_("WEAPON"), col0);
            ImGui::Checkbox(xorstr_("do misc"), &features::misc::do_misc);
            ImGui::Checkbox(xorstr_("No Recoil"), &features::misc::no_recoil);
            ImGui::Checkbox(xorstr_("No Spread"), &features::misc::no_spread);
            ImGui::Checkbox(xorstr_("No Scope Sway"), &features::misc::no_scopesway);
            ImGui::Checkbox(xorstr_("Instant Hit"), &features::misc::instant_hit);
            ImGui::Checkbox(xorstr_("Instant Aim"), &features::misc::instant_aim);
            ImGui::Checkbox(xorstr_("High Accuracy"), &features::misc::high_accuracy);
            ImGui::Checkbox(xorstr_("Fast Shot"), &features::misc::fast_shot);
            ImGui::Checkbox(xorstr_("No Fire Delay"), &features::misc::no_firedelay);
            ImGui::Checkbox(xorstr_("No Weapon Jam"), &features::misc::no_jam);
            ImGui::Checkbox(xorstr_("No Gun Restraints"), &features::misc::no_gun_restraints);
            ImGui::Checkbox(xorstr_("Super Melee"), &features::misc::super_melee);

            ImGui::NextColumn();

            Header(xorstr_("PLAYER"), col1);
            ImGui::Checkbox(xorstr_("Bypass Integrity Checks"), &features::misc::bypass_integrity);
            ImGui::Checkbox(xorstr_("Infinite Stamina (OFFLINE ONLY)"), &features::misc::infinite_stamina);
            ImGui::Checkbox(xorstr_("Free Cam"), &features::misc::free_cam);
            ImGui::Checkbox(xorstr_("Hand Chams"), &features::visuals::players::local_player::hand_chams);
            if (features::visuals::players::local_player::hand_chams) {
                int type_count = sizeof(features::visuals::players::local_player::hmaterial_names) /
                                 sizeof(features::visuals::players::local_player::hmaterial_names[0]);

                Combo(xorstr_("##HANDS"), features::visuals::players::local_player::hmaterial_names,
                      &features::visuals::players::local_player::hand_material_selection, type_count, col2 - 18.f);
            }

            ImGui::Checkbox(xorstr_("Weapon Chams"), &features::visuals::players::local_player::weapon_chams);
            if (features::visuals::players::local_player::weapon_chams) {
                int type_count = sizeof(features::visuals::players::local_player::wmaterial_names) /
                                 sizeof(features::visuals::players::local_player::wmaterial_names[0]);

                Combo(xorstr_("##WEAPON"), features::visuals::players::local_player::wmaterial_names,
                      &features::visuals::players::local_player::weapon_material_selection, type_count, col2 - 18.f);
            }

            ImGui::Checkbox(xorstr_("Local Player Chams"), &features::visuals::players::local_player::chams);
            if (features::visuals::players::local_player::chams) {
                int type_count = sizeof(features::visuals::players::local_player::bmaterial_names) /
                                 sizeof(features::visuals::players::local_player::bmaterial_names[0]);

                Combo(xorstr_("##BODY"), features::visuals::players::local_player::bmaterial_names,
                      &features::visuals::players::local_player::material_selection, type_count, col2 - 18.f);
            }

            ImGui::NextColumn();

            Header(xorstr_("WORLD"), col2);
            ImGui::Checkbox(xorstr_("Fov Changer"), &features::misc::fov_changer);
            if (features::misc::fov_changer) {
                ImGui::SetNextItemWidth(col2 - 18.f);
                ImGui::SliderFloat(xorstr_("##fov"), &features::misc::fov_value,
                                   70.f, 160.f, xorstr_("Fov: %.0f"));
            }
            ImGui::Checkbox(xorstr_("Time Changer"), &features::misc::time_changer);
            if (features::misc::time_changer) {
                ImGui::SetNextItemWidth(col2 - 18.f);
                ImGui::SliderInt(xorstr_("##time"), &features::misc::time,
                                 0, 25, xorstr_("Time: %d"));
            }
            ImGui::Checkbox(xorstr_("Remove Rain"), &features::misc::remove_rain);
            ImGui::Checkbox(xorstr_("Remove Snow"), &features::misc::remove_snow);

            ImGui::Columns(1);
        }

        ImGui::EndChild();

        ImGui::End();
        ImGui::PopStyleVar(5);
        ImGui::PopStyleColor(15);
    }
}
#endif
