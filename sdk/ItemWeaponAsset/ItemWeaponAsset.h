#ifndef UNTURNED_ITEMWEAPONASSET_H
#define UNTURNED_ITEMWEAPONASSET_H
#include "../ItemAsset/ItemAsset.h"

namespace unturned {
    namespace sdk {
        class ItemWeaponAsset : public ItemAsset {
        public:
            auto SetAllowFleshFx(bool flesh_fx) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::weapon_asset->FindField(xorstr_("<allowFleshFx>k__BackingField"))->Offset();
                }

                drv->Write<bool>((std::uint64_t) this + offset, flesh_fx);
            }

            auto SetBypassAllowedToDamagePlayer(bool bypass) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::weapon_asset->FindField(xorstr_("<bypassAllowedToDamagePlayer>k__BackingField"))->
                            Offset();
                }

                drv->Write<bool>((std::uint64_t) this + offset, bypass);
            }

            auto SetDurability(float durability) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::weapon_asset->FindField(xorstr_("durability"))->Offset();
                }

                drv->Write<float>((std::uint64_t) this + offset, durability);
            }

            auto SetRange(float range) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset) {
                    offset = classes::weapon_asset->FindField(xorstr_("range"))->Offset();
                }

                drv->Write<float>((std::uint64_t) this + offset, range);
            }
        };
    }
}


#endif //UNTURNED_ITEMWEAPONASSET_H
