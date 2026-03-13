#ifndef UNTURNED_ATTACHMENTS_H
#define UNTURNED_ATTACHMENTS_H

namespace unturned::sdk {
    class Attachment final {
    public:
        [[nodiscard]] auto GetAimHook() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::attachment->FindField(xorstr_("_aimHook"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetBarrelHook() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::attachment->FindField(xorstr_("_barrelHook"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetBarrelModel() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::attachment->FindField(xorstr_("_barrelModel"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetBarrelAsset() -> ItemBarrelAsset * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::attachment->FindField(xorstr_("_barrelAsset"))->Offset();

            std::uint64_t raw = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw)
                return 0;

            return (ItemBarrelAsset *) raw;
        }

        [[nodiscard]] auto GetReticuleHook() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::attachment->FindField(xorstr_("_reticuleHook"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetScopeHook() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::attachment->FindField(xorstr_("_scopeHook"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }

        [[nodiscard]] auto GetViewHook() -> TransformInternal {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return 0;

            if (!offset)
                offset = classes::attachment->FindField(xorstr_("_viewHook"))->Offset();

            std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!raw_trans)
                return 0;

            return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
        }
    };
}

#endif //UNTURNED_ATTACHMENTS_H
