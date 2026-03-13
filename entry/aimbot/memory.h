#ifndef UNTURNED_MEMORY_H
#define UNTURNED_MEMORY_H

namespace unturned
{
    namespace entry
    {
        namespace memory
        {
            auto MemoryAim() -> void
            {
                std::vector<sdk::cache::PlayerCache> fp;
                {
                    SRWSharedLockGuard lock(&sdk::cache::p_cache_mtx);
                    fp = sdk::cache::p_cache;
                }

                const sdk::cache::PlayerCache* target = aimbot::GetPlayer(fp);
                if (!target) return;

                if (GetAsyncKeyState(VK_LBUTTON))
                    sdk::local_player->GetLook()->GetAim().AimAt(target->base_pos);
            }
        }
    }
}
#endif //UNTURNED_MEMORY_H