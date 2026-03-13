#ifndef UNTURNED_ITEMMELEEASSET_H
#define UNTURNED_ITEMMELEEASSET_H

namespace unturned::sdk {
    class ItemMeleeAsset : public ItemWeaponAsset {
    public:
        auto SetStamina(byte stamina) -> void {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return;

            if (!offset) {
                offset = classes::melee_asset->FindField(xorstr_("_stamina"))->Offset();
            }

            drv->Write<byte>((std::uint64_t) this + offset, stamina);
        }

        auto SetStrength(float strength) -> void {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return;

            if (!offset) {
                offset = classes::melee_asset->FindField(xorstr_("_strength"))->Offset();
            }

            drv->Write<float>((std::uint64_t) this + offset, strength);
        }

        auto SetStrong(float strength) -> void {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return;

            if (!offset) {
                offset = classes::melee_asset->FindField(xorstr_("_strong"))->Offset();
            }

            drv->Write<float>((std::uint64_t) this + offset, strength);
        }
    };
}
#endif //UNTURNED_ITEMMELEEASSET_H
