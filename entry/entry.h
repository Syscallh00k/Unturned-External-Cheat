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

        camera = {
            sdk::camera->GetPosition(),
            sdk::camera->GetMatrix(),
            sdk::main_camera->GetInstance<std::uint64_t>()
        };

        if (features::visuals::items::draw_items) {
            std::vector<sdk::cache::ItemCache> fl_cache;
            {
                SRWSharedLockGuard lock(&sdk::cache::l_cache_mtx);
                fl_cache = sdk::cache::l_cache;
            }
            for (auto &item: fl_cache) {
                uVec3 position = item.data->GetPosition();

                uVec2 screen;
                if (!WorldToScreen(position, screen)) continue;

                item.screen = screen;

                visuals::DrawItems(draw, item);
            }
        }

        if (features::visuals::animals::draw_animals) {
            std::vector<sdk::cache::AnimalCache> fa_cache;
            {
                SRWSharedLockGuard lock(&sdk::cache::a_cache_mtx);
                fa_cache = sdk::cache::a_cache;
            }
            for (const auto &animal: fa_cache) {
                visuals::DrawAnimals(draw, animal);
            }
        }

        if (features::visuals::zombies::draw_zombies) {
            std::vector<sdk::cache::ZombieCache> fz_cache;
            {
                SRWSharedLockGuard lock(&sdk::cache::z_cache_mtx);
                fz_cache = sdk::cache::z_cache;
            }
            for (const auto &zombie: fz_cache)
                visuals::DrawZombies(draw, zombie);
        }

        if (features::visuals::players::draw_players) {
            std::vector<sdk::cache::PlayerCache> fp_cache;
            {
                SRWSharedLockGuard lock(&sdk::cache::p_cache_mtx);
                fp_cache = sdk::cache::p_cache;
            }
            for (const auto &player: fp_cache)
                visuals::DrawPlayers(draw, player);
        }

        if (features::aimbot::bullet_tp || features::aimbot::psilent || features::aimbot::memory)
            aimbot::DrawTarget(draw);
    }
}


#endif //UNTURNED_ENTRY_H
