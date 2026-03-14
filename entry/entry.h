#ifndef UNTURNED_ENTRY_H
#define UNTURNED_ENTRY_H

#include "../sdk/sdk.h"

#include "update/instances.h"
#include "update/players.h"
#include "update/zombies.h"
#include "update/items.h"
#include "update/animals.h"

#include "misc/misc.h"

#include "aimbot/aimbot.h"
#include "aimbot/bullettp.h"
#include "aimbot/memory.h"
#include "aimbot/psilent.h"

#include "visuals/players.h"
#include "visuals/animals.h"
#include "visuals/items.h"
#include "visuals/zombies.h"

namespace unturned::entry {
    auto EntryPoint(ImDrawList *draw) -> void {
        if (!sdk::InGame()) return;

        AcquireSRWLockExclusive(&camera_mtx);
        camera = {
            sdk::camera->GetPosition(),
            sdk::camera->GetMatrix(),
            sdk::main_camera->GetInstance<std::uint64_t>()
        };
        ReleaseSRWLockExclusive(&camera_mtx);

        std::vector<sdk::cache::PlayerCache> fp_cache;
        std::vector<sdk::cache::ZombieCache> fz_cache;
        std::vector<sdk::cache::AnimalCache> fa_cache;
        std::vector<sdk::cache::ItemCache> fl_cache;

        {
            SRWSharedLockGuard pl(&sdk::cache::p_cache_mtx);
            fp_cache = sdk::cache::p_cache;
        }
        {
            SRWSharedLockGuard zl(&sdk::cache::z_cache_mtx);
            fz_cache = sdk::cache::z_cache;
        }
        {
            SRWSharedLockGuard al(&sdk::cache::a_cache_mtx);
            fa_cache = sdk::cache::a_cache;
        }
        {
            SRWSharedLockGuard ll(&sdk::cache::l_cache_mtx);
            fl_cache = sdk::cache::l_cache;
        }

        if (features::visuals::items::draw_items) {
            for (auto &item : fl_cache) {

                uVec3 position = item.data->GetPosition();

                uVec2 screen;
                if (!WorldToScreen(position, screen)) continue;

                item.screen = screen;
                visuals::DrawItems(draw, item);
            }
        }

        if (features::visuals::animals::draw_animals) {
            for (const auto &animal : fa_cache)
                visuals::DrawAnimals(draw, animal);
        }

        if (features::visuals::zombies::draw_zombies) {
            for (auto &zombie : fz_cache) {
                auto bounds = zombie.pointer->GetBounds();

                if (!bounds.on_screen || bounds.IsEmpty())
                    continue;

                zombie.bounds = bounds;

                visuals::DrawZombies(draw, zombie);
            }

        }

        if (features::visuals::players::draw_players) {
            for (auto &d_player : fp_cache) {
                sdk::Player* player = d_player.pointer->GetPlayer();
                if (!player) continue;

                auto bounds = player->GetAnimator()->GetBounds();
                if (!bounds.on_screen || bounds.IsEmpty())
                    continue;

                 d_player.bounds = bounds;

                visuals::DrawPlayers(draw, d_player);
            }

        }

        if (features::aimbot::bullet_tp || features::aimbot::psilent || features::aimbot::memory)
            aimbot::DrawTarget(draw);
    }
}
#endif //UNTURNED_ENTRY_H
