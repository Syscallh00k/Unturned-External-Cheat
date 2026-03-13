#ifndef UNTURNED_AIMBOT_H
#define UNTURNED_AIMBOT_H

namespace unturned
{
    namespace entry
    {
        namespace aimbot
        {
            const sdk::cache::PlayerCache* GetPlayer(const std::vector<sdk::cache::PlayerCache>& players)
            {
                float closest = FLT_MAX;
                const sdk::cache::PlayerCache* best = nullptr;

                for (const auto& c : players)
                {
                    if (!c.valid) continue;

                    uVec2 screen;
                    if (!WorldToScreen(c.base_pos, screen)) continue;
                    if (screen.IsZero()) continue;

                    float delta_x = (global::screen_size.x * 0.5f) - screen.x;
                    float delta_y = (global::screen_size.y * 0.5f) - screen.y;
                    float length = delta_x * delta_x + delta_y * delta_y;

                    if (length < closest && length <= (features::aimbot::fov_size * features::aimbot::fov_size))
                    {
                        closest = length;
                        best = &c;
                    }
                }

                return best;
            }

            const sdk::cache::ZombieCache* GetZombie(const std::vector<sdk::cache::ZombieCache>& zombies)
            {
                float closest = FLT_MAX;
                const sdk::cache::ZombieCache* best = nullptr;

                for (const auto& c : zombies)
                {
                    if (!c.valid) continue;
                    if (c.chest_pos.IsZero()) continue;
                    if (c.distance >= features::aimbot::max_distance) continue;

                    uVec2 screen;
                    if (!WorldToScreen(c.chest_pos, screen)) continue;
                    if (screen.IsZero()) continue;

                    float delta_x = (global::screen_size.x * 0.5f) - screen.x;
                    float delta_y = (global::screen_size.y * 0.5f) - screen.y;
                    float length = delta_x * delta_x + delta_y * delta_y;

                    float fov_sq = features::aimbot::fov_size * features::aimbot::fov_size;
                    if (length < closest && length <= fov_sq)
                    {
                        closest = length;
                        best = &c;
                    }
                }

                return best;
            }

            auto ResolveTarget(uVec3& out_pos) -> bool
            {
                std::vector<sdk::cache::PlayerCache> fp;
                {
                    SRWSharedLockGuard lock(&sdk::cache::p_cache_mtx);
                    fp = sdk::cache::p_cache;
                }

                const sdk::cache::PlayerCache* p_target = GetPlayer(fp);
                if (p_target)
                {
                    out_pos = p_target->head_pos;
                    return true;
                }

                if (features::aimbot::zombies)
                {
                    std::vector<sdk::cache::ZombieCache> fz;
                    {
                        SRWSharedLockGuard lock(&sdk::cache::z_cache_mtx);
                        fz = sdk::cache::z_cache;
                    }

                    const sdk::cache::ZombieCache* z_target = GetZombie(fz);
                    if (z_target)
                    {
                        out_pos = z_target->chest_pos;
                        return true;
                    }
                }
                return false;
            }

            void DrawTarget(ImDrawList* draw)
            {
                uVec3 target_pos;
                if (!aimbot::ResolveTarget(target_pos)) return;

                uVec2 screen;
                if (!WorldToScreen(target_pos, screen) || screen.IsZero()) return;

                if (features::aimbot::target_line)
                    ddraw::OutlineLine(draw,
                                       ImVec2(global::screen_size.x * 0.5f, global::screen_size.y * 0.5f),
                                       ImVec2(screen.x, screen.y),
                                       ImColor(features::aimbot::colors::target_line[0],
                                               features::aimbot::colors::target_line[1],
                                               features::aimbot::colors::target_line[2], 255.f));

                if (features::aimbot::target_text)
                    ddraw::OutlineText(draw,
                                       ImVec2(screen.x, screen.y),
                                       ImColor(features::aimbot::colors::target_text[0],
                                               features::aimbot::colors::target_text[1],
                                               features::aimbot::colors::target_text[2], 255.f),
                                       xorstr_("X"));
            }
        }
    }
}

#endif //UNTURNED_AIMBOT_H