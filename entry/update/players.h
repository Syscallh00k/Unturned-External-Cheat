#ifndef UNTURNED_PLAYERS_H
#define UNTURNED_PLAYERS_H

namespace unturned
{
    namespace entry
    {
        namespace update
        {
            auto UpdatePlayers() -> void
            {
                if (!sdk::InGame()) return;

                uVec3 local_pos = sdk::local_player->GetMovement()->GetLastUpdatePos();
                auto perspective = sdk::local_player->GetLook()->GetPerspective();

                if (local_pos.IsZero()) return;

                if (features::visuals::players::draw_players)
                {
                    sdk::List* steam_list = sdk::provider->GetSteamPlayers();
                    if (steam_list)
                    {
                        int size = steam_list->GetSize();
                        int max_size = sdk::provider->GetMaxPlayers();
                        if (size > 0 && size <= max_size)
                        {
                            std::vector<sdk::cache::PlayerCache> tp_cache;
                            tp_cache.reserve(size);

                            for (int i = 0; i < size; i++)
                            {
                                sdk::SteamPlayer* s_player = steam_list->GetEntry<sdk::SteamPlayer*>(i);
                                if (!s_player) continue;

                                sdk::Player* player = s_player->GetPlayer();
                                if (!player) continue;

                                if (player == sdk::local_player)
                                {
                                    if (features::misc::bypass_integrity)
                                    {
                                        sdk::SteamPlayerID* s_id = s_player->GetSteamPlayerID();
                                        if (s_id)
                                        {
                                            sdk::CSteamID* c_id = s_id->GetSteamID();
                                            if (c_id)
                                            {
                                                c_id->SetSteamID(76561198036822957UL);
                                                s_id->SetCharacterName(xorstr_(L"Debug"));
                                            }
                                        }
                                    }
                                    continue;
                                }

                                sdk::PlayerLife* life = player->GetLife();
                                if (!life || life->IsDead()) continue;

                                sdk::PlayerMovement* mov = player->GetMovement();
                                if (!mov) continue;

                                sdk::PlayerAnimator* anim = player->GetAnimator();
                                if (!anim) continue;

                                sdk::cache::PlayerCache c;
                                c.base_pos = mov->GetLastUpdatePos();
                                c.distance = local_pos.DistTo(c.base_pos);
                                if (c.distance >= features::visuals::players::max_distance) continue;

                                c.bounds = anim->GetBounds(perspective, features::visuals::players::expansion);
                                if (!c.bounds.on_screen) continue;

                                // cache skeleton once
                                sdk::TransformInternal skeleton = anim->GetThirdSkeleton();
                                if (!skeleton.IsValid()) continue;

                                c.head_pos = skeleton.GetBoneByIndex((int)structs::PlayerBone::Skull).Position();

                                if (features::visuals::players::view_angles)
                                {
                                    sdk::PlayerLook* look = player->GetLook();
                                    if (look)
                                    {
                                        c.eye_forward = look->GetAim().Forward();
                                        c.eye_pos = c.head_pos;
                                    }
                                }

                                c.health = life->GetHealth();

                                sdk::physx::IsVisible(local_pos, c.head_pos) ? c.visible = true : c.visible = false;

                                sdk::SteamPlayerID* sid = s_player->GetSteamPlayerID();
                                if (sid) c.username = sid->GetPlayerName();

                                if (features::visuals::players::held_item)
                                {
                                    sdk::PlayerEquipment* eq = player->GetEquipment();
                                    if (eq)
                                    {
                                        sdk::ItemAsset* ia = eq->GetItemAsset();
                                        if (ia) c.held_item_name = ia->GetItemName();
                                    }
                                }

                                c.valid = true;
                                tp_cache.push_back(c);
                            }

                            SRWExclusiveLockGuard lock(&sdk::cache::p_cache_mtx);
                            sdk::cache::p_cache.swap(tp_cache);
                        }
                    }
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
    }
}
#endif //UNTURNED_PLAYERS_H