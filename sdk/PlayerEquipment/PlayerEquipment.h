#ifndef UNTURNED_PLAYEREQUIPMENT_H
#define UNTURNED_PLAYEREQUIPMENT_H

namespace unturned::sdk {
    class PlayerEquipment {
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

        auto GetThirdModel() -> TransformInternal {
            static std::uint64_t offset = NULL;
            if (!(std::uint64_t) this) return 0;
            if (!offset)
                offset = classes::player_equipment->FindField(xorstr_("_thirdModel"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret) return 0;

            return TransformInternal(drv->Read<std::uint64_t>(ret + 0x10));
        }

        auto GetFirstModel() -> TransformInternal {
            static std::uint64_t offset = NULL;
            if (!(std::uint64_t) this) return 0;
            if (!offset)
                offset = classes::player_equipment->FindField(xorstr_("_firstModel"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret) return 0;

            return sdk::TransformInternal(drv->Read<std::uint64_t>(ret + 0x10));
        }

        [[nodiscard]] auto GetFirstMaterial() -> Material * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::player_equipment->FindField(xorstr_("-firstModel"))->Offset();

            std::uint64_t managed = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!managed)
                return {};

            std::uint64_t native = drv->Read<std::uint64_t>(managed + 0x10);
            if (!native)
                return {};

            return reinterpret_cast<Material *>(native);
        }

        [[nodiscard]] auto GetThirdMaterial() -> Material * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::player_equipment->FindField(xorstr_("_thirdModel"))->Offset();

            std::uint64_t managed = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!managed)
                return {};

            std::uint64_t native = drv->Read<std::uint64_t>(managed + 0x10);
            if (!native)
                return {};

            return reinterpret_cast<Material *>(native);
        }
    };
}
#endif //UNTURNED_PLAYEREQUIPMENT_H
