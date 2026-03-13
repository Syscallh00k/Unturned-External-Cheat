#ifndef UNTURNED_VISUALS_PLAYERS_H
#define UNTURNED_VISUALS_PLAYERS_H

namespace unturned::entry::visuals {
    auto DrawPlayers(ImDrawList *draw, const sdk::cache::PlayerCache &c) -> void {
        if (!c.valid || !c.bounds.on_screen) return;

        float box_width = c.bounds.right - c.bounds.left;
        float box_height = c.bounds.bottom - c.bounds.top;
        float center_x = (c.bounds.left + c.bounds.right) * 0.5f;

        if (features::visuals::players::filled_box)
            ddraw::DrawFilledBox(c.bounds.left, c.bounds.top, box_width, box_height,
                                 ImColor(15.f, 15.f, 15.f, 155.f), 1.f);

        if (features::visuals::players::box)
            ddraw::DrawBox(c.bounds.left, c.bounds.top, box_width, box_height,
                           ImColor(features::visuals::players::colors::box[0],
                                   features::visuals::players::colors::box[1],
                                   features::visuals::players::colors::box[2], 255.f), 1.f);

        if (features::visuals::players::corner_box)
            ddraw::DrawCorneredBox(c.bounds.left, c.bounds.top, box_width, box_height,
                                   ImColor(features::visuals::players::colors::box[0],
                                           features::visuals::players::colors::box[1],
                                           features::visuals::players::colors::box[2], 255.f), 1.f);

        if (features::visuals::players::username && !c.username.empty())
            ddraw::OutlineText(draw, ImVec2(center_x, c.bounds.top - 15),
                               ImColor(features::visuals::players::colors::username[0],
                                       features::visuals::players::colors::username[1],
                                       features::visuals::players::colors::username[2], 255.f),
                               c.username.c_str());

        if (features::visuals::players::distance) {
            std::string dist_text = std::to_string((int) c.distance) + "M";
            int drop = 1;

            if (features::visuals::players::held_item && !c.held_item_name.empty())
                drop = 12;

            ddraw::OutlineText(draw, ImVec2(center_x, c.bounds.bottom + drop),
                               ImColor(features::visuals::players::colors::distance[0],
                                       features::visuals::players::colors::distance[1],
                                       features::visuals::players::colors::distance[2], 255.f),
                               dist_text.c_str());
        }

        if (features::visuals::players::held_item && !c.held_item_name.empty())
            ddraw::OutlineText(draw, ImVec2(center_x, c.bounds.bottom + 1),
                               ImColor(features::visuals::players::colors::held_item[0],
                                       features::visuals::players::colors::held_item[1],
                                       features::visuals::players::colors::held_item[2], 255.f),
                               c.held_item_name.c_str());

        if (features::visuals::players::health_bar) {
            ImColor color = c.health > 75
                                ? ImColor(0, 255, 132, 255)
                                : c.health > 25
                                      ? ImColor(255, 111, 0, 255)
                                      : ImColor(255, 0, 64, 255);
            ddraw::DrawHealthBar(c.bounds.left, c.bounds.top, box_height, c.health, 100, color);
        }

        if (features::visuals::players::view_angles) {
            uVec3 look_target = {
                c.eye_pos.x + c.eye_forward.x * 1.1f,
                c.eye_pos.y + c.eye_forward.y * 1.1f,
                c.eye_pos.z + c.eye_forward.z * 1.1f
            };
            uVec2 eye_screen, target_screen;
            if (WorldToScreen(c.eye_pos, eye_screen)
                && WorldToScreen(look_target, target_screen))
                if (!eye_screen.IsZero() && !target_screen.IsZero())
                    ddraw::OutlineLine(draw,
                                       ImVec2(eye_screen.x, eye_screen.y),
                                       ImVec2(target_screen.x, target_screen.y),
                                       ImColor(features::visuals::players::colors::view_angles[0],
                                               features::visuals::players::colors::view_angles[1],
                                               features::visuals::players::colors::view_angles[2], 255.f),
                                       3.5f);
        }
    }
}
#endif //UNTURNED_VISUALS_PLAYERS_H
