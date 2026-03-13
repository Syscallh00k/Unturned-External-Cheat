#ifndef UNTURNED_ZOMBIES_H
#define UNTURNED_ZOMBIES_H

namespace unturned
{
    namespace entry
    {
        namespace update
        {
            auto UpdateZombies() -> void
            {
                if (!sdk::InGame()) return;

                uVec3 local_pos = sdk::local_player->GetMovement()->GetLastUpdatePos();
                if (local_pos.IsZero()) return;

                if (features::visuals::zombies::draw_zombies)
                {
                    sdk::List* z_regions = sdk::zombie_manager->GetZombiesRegion();
                    if (z_regions)
                    {
                        std::vector<sdk::cache::ZombieCache> tz_cache;

                        for (uint32_t r = 0; r < z_regions->GetSize(); r++)
                        {
                            sdk::ZombieRegion* z_region = drv->Read<sdk::ZombieRegion*>(
                                (std::uint64_t)z_regions + 0x20 + (r * 8));
                            if (!z_region) continue;

                            sdk::List* zombie_list = z_region->GetZombies();
                            if (!zombie_list) continue;

                            for (uint32_t i = 0; i < zombie_list->GetSize(); i++)
                            {
                                sdk::Zombie* zombie = zombie_list->GetEntry<sdk::Zombie*>(i);
                                if (!zombie || zombie->IsDead()) continue;

                                uVec3 position = zombie->GetLastUpdatedPosition();
                                if (position.IsZero()) continue;

                                float distance = local_pos.DistTo(position);
                                if (distance >= features::visuals::zombies::max_distance) continue;

                                BoxBounds bounds = zombie->GetBounds(features::visuals::zombies::expansion);
                                if (!bounds.on_screen || bounds.IsEmpty()) continue;

                                sdk::cache::ZombieCache c;
                                c.bounds = bounds;
                                c.distance = distance;
                                c.health = zombie->GetHealth();
                                c.max_health = zombie->GetMaxHealth();

                                sdk::TransformInternal skeleton = zombie->GetSkeleton();
                                if (!skeleton.IsValid()) continue;

                                c.skull_pos = skeleton.GetBoneByIndex((int)structs::ZombieBone::Skull).Position();

                                sdk::TransformInternal chest = skeleton.GetBoneByIndex((int)structs::ZombieBone::Chest);

                                c.chest_pos = chest.Position();
                                c.chest_forward = chest.Forward();

                                if (features::visuals::zombies::view_angles)
                                {
                                    c.eye_pos = c.skull_pos;
                                    c.eye_forward = zombie->GetEyes().Forward();
                                }
                                sdk::physx::IsVisible(local_pos, c.skull_pos) ? c.visible = true : c.visible = false;


                                c.valid = true;
                                tz_cache.push_back(c);
                            }
                        }

                        SRWExclusiveLockGuard lock(&sdk::cache::z_cache_mtx);
                        sdk::cache::z_cache.swap(tz_cache);
                    }
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
    }
}
#endif //UNTURNED_ZOMBIES_H