#ifndef UNTURNED_HUMANCLOTHES_H
#define UNTURNED_HUMANCLOTHES_H

namespace unturned::sdk {
    class HumanClothes {
    public:
        [[nodiscard]] auto GetCharacterMeshRenderers() -> Array * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::human_clothes->FindField(xorstr_("characterMeshRenderers"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return (Array *) ret;
        }

        [[nodiscard]] auto GetHumanMeshes() -> Array * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::human_clothes->FindField(xorstr_("humanMeshes"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return (Array *) ret;
        }

        [[nodiscard]] auto GetMaterialClothing() -> Material * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::human_clothes->FindField(xorstr_("materialClothing"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            std::uint64_t nativePtr = drv->Read<std::uint64_t>(ret + 0x10);
            if (!nativePtr)
                return {};

            return reinterpret_cast<Material *>(nativePtr);
        }
    };
}
#endif //UNTURNED_HUMANCLOTHES_H