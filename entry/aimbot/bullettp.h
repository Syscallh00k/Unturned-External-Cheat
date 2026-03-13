#ifndef UNTURNED_BULLETTP_H
#define UNTURNED_BULLETTP_H

namespace unturned
{
    namespace entry
    {
        namespace bullettp
        {
            auto BulletTP() -> void
            {
                if (!sdk::InGame()) return;

                uVec3 target_pos;
                if (!aimbot::ResolveTarget(target_pos)) return;

                if (GetAsyncKeyState(0x06))
                    sdk::local_player->GetLook()->GetAim().SetWorldPosition(target_pos);
            }
        }
    }
}
#endif //UNTURNED_BULLETTP_H