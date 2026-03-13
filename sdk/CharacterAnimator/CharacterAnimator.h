#ifndef UNTURNED_CHARACTERANIMATOR_H
#define UNTURNED_CHARACTERANIMATOR_H

namespace unturned::sdk {
    class CharacterAnimator final {
    public:
        [[nodiscard]] auto GetLeftShoulder() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::character_animator->FindField(xorstr_("leftShoulder"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetRightShoulder() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::character_animator->FindField(xorstr_("rightShoulder"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetSkull() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::character_animator->FindField(xorstr_("skull"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);

            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetSpine() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::character_animator->FindField(xorstr_("spine"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }
    };
}
#endif //UNTURNED_CHARACTERANIMATOR_H
