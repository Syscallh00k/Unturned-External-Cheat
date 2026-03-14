#ifndef UNTURNED_ANIMALS_H
#define UNTURNED_ANIMALS_H

namespace unturned::entry::update {
    auto UpdateAnimals() -> void {
        if (!sdk::InGame()) return;

        uVec3 local_pos = sdk::local_player->GetMovement()->GetLastUpdatePos();
        if (local_pos.IsZero()) return;

        if (features::visuals::animals::draw_animals) {
            sdk::List *animal_list = sdk::animal_manager->GetAnimals();
            if (animal_list) {
                std::vector<sdk::cache::AnimalCache> ta_cache;

                int size = animal_list->GetSize();

                ta_cache.reserve(size);

                for (uint32_t i = 0; i < size; i++) {
                    sdk::Animal *animal = animal_list->GetEntry<sdk::Animal *>(i);
                    if (!animal || animal->GetIsDead()) continue;

                    uVec3 position = animal->GetLastUpdatedPosition();
                    if (position.IsZero()) continue;

                    float distance = local_pos.DistTo(position);
                    if (distance >= features::visuals::animals::max_distance) continue;

                    BoxBounds bounds = animal->GetBounds(1);
                    if (!bounds.on_screen || bounds.IsEmpty()) continue;

                    sdk::cache::AnimalCache c;
                    c.bounds = bounds;
                    c.distance = distance;
                    c.health = animal->GetHealth();

                    if (features::visuals::animals::chams) {
                        sdk::SkinnedMeshRenderer *f_renderer = animal->GetFirstRenderer();
                        sdk::SkinnedMeshRenderer *s_renderer = animal->GetFirstRenderer();

                        std::uint64_t mat_id = features::visuals::animals::material_id;

                        f_renderer->SetMaterial(mat_id);
                        s_renderer->SetMaterial(mat_id);
                    }

                    sdk::AnimalAsset *asset = animal->GetAnimalAsset();
                    if (asset) c.name = asset->GetAnimalName();

                    c.valid = true;
                    ta_cache.push_back(c);
                }

                SRWExclusiveLockGuard lock(&sdk::cache::a_cache_mtx);
                sdk::cache::a_cache.swap(ta_cache);
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(3));
    }
}
#endif //UNTURNED_ANIMALS_H
