#ifndef UNTURNED_PSILENT_H
#define UNTURNED_PSILENT_H

namespace unturned
{
    namespace entry
    {
        namespace psilent
        {
            auto PSilent() -> void
            {
                if (!sdk::InGame()) return;

                uVec3 target_pos;
                if (!aimbot::ResolveTarget(target_pos)) return;

                uVec2 screen;
                if (!WorldToScreen(target_pos, screen)) return;

                if (GetAsyncKeyState(0x06))
                    sdk::local_player->GetLook()->GetAim().AimAt(target_pos);
            }
        }
    }
}
#endif //UNTURNED_PSILENT_H