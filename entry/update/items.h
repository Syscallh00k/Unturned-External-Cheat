#ifndef UNTURNED_ITEMS_H
#define UNTURNED_ITEMS_H

namespace unturned
{
    namespace entry
    {
        namespace update
        {
            auto UpdateItems() -> void
            {
                if (!sdk::InGame()) return;

                if (features::visuals::items::draw_items)
                {
                    sdk::List* l_regions = sdk::item_manager->GetItemRegion();
                    if (!l_regions) return;

                    uVec3 local_pos = sdk::local_player->GetMovement()->GetLastUpdatePos();
                    std::vector<sdk::cache::ItemCache> tl_cache;

                    uint32_t region_count = l_regions->GetSize();
                    for (uint32_t r = 0; r < region_count; r++)
                    {
                        sdk::ItemRegion* l_region = drv->Read<sdk::ItemRegion*>(
                            (std::uint64_t)l_regions + 0x20 + (r * 8));
                        if (!l_region) continue;

                        sdk::List* item_list = l_region->GetItemList();
                        if (!item_list) continue;

                        uint32_t item_count = item_list->GetSize();
                        if (item_count == 0 || item_count > 2048) continue;

                        for (uint32_t i = 0; i < item_count; i++)
                        {
                            sdk::ItemData* item_data = item_list->GetEntry<sdk::ItemData*>(i);
                            if (!item_data) continue;

                            uVec3 position = item_data->GetPosition();
                            if (position.IsZero()) continue;

                            sdk::Item* item = item_data->GetItem();
                            if (!item) continue;

                            int id = item->GetID();
                            if (id == 0) continue;

                            structs::ItemSorted sorted = item->SortItem();
                            if (sorted.id == 0) continue;

                            bool type_allowed = false;
                            for (int t = 0; t < IM_ARRAYSIZE(features::visuals::items::item_types_str); ++t)
                            {
                                if (features::visuals::items::item_types_selected[t] &&
                                    sorted.type == features::visuals::items::item_types_str[t])
                                {
                                    type_allowed = true;
                                    break;
                                }
                            }
                            if (!type_allowed) continue;

                            float distance = local_pos.DistTo(position);
                            if (distance >= features::visuals::items::max_distance) continue;


                            sdk::cache::ItemCache c;
                            c.data = item_data;
                            c.distance = distance;
                            c.sorted = sorted;
                            c.valid = true;
                            tl_cache.push_back(c);
                        }
                    }

                    SRWExclusiveLockGuard lock(&sdk::cache::l_cache_mtx);
                    sdk::cache::l_cache.swap(tl_cache);
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
    }
}
#endif //UNTURNED_ITEMS_H