#ifndef UNTURNED_PLAYEREQUIPMENT_H
#define UNTURNED_PLAYEREQUIPMENT_H

namespace unturned {
    namespace sdk {
        class PlayerEquipment final {
        public:
            [[nodiscard]] auto GetItemAsset() -> ItemAsset * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_equipment->FindField(xorstr_("_asset"))->Offset();

                std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return (ItemAsset *) ret;
            }

            [[nodiscard]] auto GetUseableGun() -> UseableGun * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_equipment->FindField(xorstr_("_useable"))->Offset();

                std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return (UseableGun *) ret;
            }

            [[nodiscard]] auto GetGunAsset() -> ItemGunAsset * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_equipment->FindField(xorstr_("_asset"))->Offset();

                std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                if (GetItemAsset()->GetItemType() == structs::EItemType::GUN)
                    return (ItemGunAsset *) ret;

                return nullptr;
            }

            [[nodiscard]] auto GetMeleeAsset() -> ItemMeleeAsset * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player_equipment->FindField(xorstr_("_asset"))->Offset();

                std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                if (this->GetItemAsset()->GetItemType() == structs::MELEE)
                    return (ItemMeleeAsset *) ret;

                return nullptr;
            }
        };
    }
}

#endif //UNTURNED_PLAYEREQUIPMENT_H
