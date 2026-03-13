#ifndef UNTURNED_BULLETINFO_H
#define UNTURNED_BULLETINFO_H

namespace unturned::sdk {
    class BulletInfo final {
    public:
        auto GetOrigin() -> uVec3 {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::bullet_info->FindField(xorstr_("origin"))->
                        Offset();

            return drv->Read<uVec3>((std::uint64_t) this + offset);
        }

        auto SetOrigin(uVec3 origin) -> void {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return;

            if (!offset)
                offset = classes::bullet_info->FindField(xorstr_("origin"))->
                        Offset();

            drv->Write<uVec3>((std::uint64_t) this + offset, origin);
        }

        auto GetAimDirection() -> uVec3 {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::bullet_info->FindField(xorstr_("<ApproximatePlayerAimDirection>k__BackingField"))
                        ->
                        Offset();

            return drv->Read<uVec3>((std::uint64_t) this + offset);
        }

        auto SetAimDirection(uVec3 dir) -> void {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return;

            if (!offset)
                offset = classes::bullet_info->FindField(xorstr_("<ApproximatePlayerAimDirection>k__BackingField"))
                        ->
                        Offset();

            drv->Write<uVec3>((std::uint64_t) this + offset, dir);
        }

        auto GetVelocity() -> uVec3 {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::bullet_info->FindField(xorstr_("<velocity>k__BackingField"))->
                        Offset();

            return drv->Read<uVec3>((std::uint64_t) this + offset);
        }

        auto SetVelocity(uVec3 veclocity) -> void {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return;

            if (!offset)
                offset = classes::bullet_info->FindField(xorstr_("<velocity>k__BackingField"))->
                        Offset();

            drv->Write<uVec3>((std::uint64_t) this + offset, veclocity);
        }

        auto GetDirection() -> uVec3 {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::bullet_info->FindField(xorstr_("<velocity>k__BackingField"))->
                        Offset();

            return drv->Read<uVec3>((std::uint64_t) this + offset).Normalized();
        }

        auto GetPosition() -> uVec3 {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::bullet_info->FindField(xorstr_("<position>k__BackingField"))->
                        Offset();

            return drv->Read<uVec3>((std::uint64_t) this + offset);
        }

        auto SetPosition(uVec3 position) -> void {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return;

            if (!offset)
                offset = classes::bullet_info->FindField(xorstr_("<position>k__BackingField"))->
                        Offset();

            drv->Write<uVec3>((std::uint64_t) this + offset, position);
        }

        [[nodiscard]] auto GetBarrelAsset() -> ItemBarrelAsset * {
            static std::uint64_t offset = NULL;

            if (!(std::uint64_t) this)
                return {};

            if (!offset)
                offset = classes::bullet_info->FindField(xorstr_("barrelAsset"))->Offset();

            std::uint64_t ret = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            if (!ret)
                return {};

            return (ItemBarrelAsset *) ret;
        }
    };
}
#endif //UNTURNED_BULLETINFO_H
