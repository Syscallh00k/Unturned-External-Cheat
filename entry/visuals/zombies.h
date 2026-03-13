#ifndef UNTURNED_VISUALS_ZOMBIES_H
#define UNTURNED_VISUALS_ZOMBIES_H

namespace unturned::entry::visuals {
    auto DrawZombies(ImDrawList *draw, const sdk::cache::ZombieCache &c) -> void {
        if (!c.valid || !c.bounds.on_screen) return;

        float box_width = c.bounds.right - c.bounds.left;
        float box_height = c.bounds.bottom - c.bounds.top;
        float center_x = (c.bounds.left + c.bounds.right) * 0.5f;

        ddraw::OutlineText(draw, ImVec2(center_x, c.bounds.top - 15),
                           c.visible ? ImColor(0, 255, 0, 255) : ImColor(255, 0, 0, 255),
                           xorstr_("Zombie"));

        if (features::visuals::zombies::filled_box)
            ddraw::DrawFilledBox(c.bounds.left, c.bounds.top, box_width, box_height,
                                 ImColor(15.f, 15.f, 15.f, 155.f), 1.f);

        if (features::visuals::zombies::box)
            ddraw::DrawBox(c.bounds.left, c.bounds.top, box_width, box_height,
                           ImColor(features::visuals::zombies::colors::box[0],
                                   features::visuals::zombies::colors::box[1],
                                   features::visuals::zombies::colors::box[2], 255.f), 1.f);

        if (features::visuals::zombies::corner_box)
            ddraw::DrawCorneredBox(c.bounds.left, c.bounds.top, box_width, box_height,
                                   ImColor(features::visuals::zombies::colors::box[0],
                                           features::visuals::zombies::colors::box[1],
                                           features::visuals::zombies::colors::box[2], 255.f), 1.f);

        if (features::visuals::zombies::distance) {
            std::string dist_text = std::to_string((int) c.distance) + xorstr_("M");
            ddraw::OutlineText(draw, ImVec2(center_x, c.bounds.bottom + 3),
                               ImColor(features::visuals::zombies::colors::distance[0],
                                       features::visuals::zombies::colors::distance[1],
                                       features::visuals::zombies::colors::distance[2], 255.f),
                               dist_text.c_str());
        }

        if (features::visuals::zombies::health_bar) {
            ImColor color = c.health > 75
                                ? ImColor(0, 255, 132, 255)
                                : c.health > 25
                                      ? ImColor(255, 111, 0, 255)
                                      : ImColor(255, 0, 64, 255);
            ddraw::DrawHealthBar(c.bounds.left, c.bounds.top, box_height, c.health, c.max_health, color);
        }

        if (features::visuals::zombies::view_angles) {
            uVec3 look_target = {
                c.eye_pos.x + c.eye_forward.x * 1.1f,
                c.eye_pos.y + c.eye_forward.y * 1.1f,
                c.eye_pos.z + c.eye_forward.z * 1.1f
            };
            uVec2 eye_screen, target_screen;
            if (WorldToScreen(c.eye_pos, eye_screen) && WorldToScreen(look_target, target_screen))
                ddraw::OutlineLine(draw,
                                   ImVec2(eye_screen.x, eye_screen.y),
                                   ImVec2(target_screen.x, target_screen.y),
                                   ImColor(features::visuals::zombies::colors::view_angles[0],
                                           features::visuals::zombies::colors::view_angles[1],
                                           features::visuals::zombies::colors::view_angles[2], 255.f), 3.5f);
        }

        if (features::visuals::zombies::box_3d) {
            uVec3 fwd_flat = {c.chest_forward.x, 0.f, c.chest_forward.z};
            const float fwd_len = fwd_flat.Length();

            if (fwd_len > 0.001f) {
                fwd_flat = fwd_flat * (1.f / fwd_len);

                const uVec3 world_up = {0.f, 1.f, 0.f};
                const uVec3 right = world_up.Cross(fwd_flat).Normalized();

                constexpr float half_w = 0.55f;
                constexpr float half_d = 0.75f;
                constexpr float half_h = 0.85f;

                const uVec3 center = {c.eye_pos.x, c.eye_pos.y - half_h, c.eye_pos.z};

                uVec3 world_corners[8] = {
                    center - right * half_w - fwd_flat * half_d + world_up * half_h,
                    center + right * half_w - fwd_flat * half_d + world_up * half_h,
                    center + right * half_w + fwd_flat * half_d + world_up * half_h,
                    center - right * half_w + fwd_flat * half_d + world_up * half_h,

                    center - right * half_w - fwd_flat * half_d - world_up * half_h,
                    center + right * half_w - fwd_flat * half_d - world_up * half_h,
                    center + right * half_w + fwd_flat * half_d - world_up * half_h,
                    center - right * half_w + fwd_flat * half_d - world_up * half_h,
                };

                ImVec2 screen_corners[8];
                bool all_on = true;

                for (int i = 0; i < 8; i++) {
                    uVec2 tmp;
                    if (!WorldToScreen(world_corners[i], tmp))
                        all_on = false;
                    screen_corners[i] = ImVec2(tmp.x, tmp.y);
                }

                if (all_on)
                    ddraw::Draw3DBox(draw, screen_corners,
                                     ImColor(
                                         features::visuals::zombies::colors::box[0],
                                         features::visuals::zombies::colors::box[1],
                                         features::visuals::zombies::colors::box[2], 255.f
                                     ), 1.f);
            }
        }

        if (features::visuals::zombies::follow_box) {
            uVec3 fwd_flat = {c.chest_forward.x, 0.f, c.chest_forward.z};
            float fwd_len = fwd_flat.Length();

            if (fwd_len > 0.001f) {
                fwd_flat = fwd_flat * (1.f / fwd_len);

                const uVec3 world_up = {0.f, 1.f, 0.f};
                uVec3 right = world_up.Cross(fwd_flat).Normalized();

                constexpr float half_w = 0.55f;
                constexpr float half_h = 0.95f;

                uVec3 foot = {c.eye_pos.x, c.eye_pos.y - (half_h * 2.f), c.eye_pos.z};
                foot = foot - fwd_flat * 0.2f;
                uVec3 world_corners[4] = {
                    foot + right * -half_w + world_up * (half_h * 2.f),
                    foot + right * half_w + world_up * (half_h * 2.f),
                    foot + right * half_w,
                    foot + right * -half_w,
                };

                ImVec2 screen_corners[4];
                bool all_on = true;

                for (int i = 0; i < 4; i++) {
                    uVec2 tmp;
                    if (!WorldToScreen(world_corners[i], tmp))
                        all_on = false;
                    screen_corners[i] = ImVec2(tmp.x, tmp.y);
                }

                if (all_on)
                    ddraw::DrawOrientedBox(draw, screen_corners,
                                           ImColor(
                                               features::visuals::zombies::colors::box[0],
                                               features::visuals::zombies::colors::box[1],
                                               features::visuals::zombies::colors::box[2], 255.f
                                           ), 1.f);
            }
        }
    }
}
#endif //UNTURNED_VISUALS_ZOMBIES_H
