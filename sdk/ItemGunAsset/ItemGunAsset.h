#ifndef UNTURNED_ITEMGUNASSET_H
#define UNTURNED_ITEMGUNASSET_H

namespace unturned::sdk {
        class ItemGunAsset : public ItemWeaponAsset {
        public:
            auto SetFireRate(byte rate) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("firerate"))->Offset();

                drv->Write<byte>((std::uint64_t) this + offset, rate);
            }

            auto SetRecoilCrouch(float recoil) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("recoilCrouch"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, recoil);
            }

            auto SetRecoilMaxX(float recoil) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("recoilMax_x"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, recoil);
            }

            auto SetRecoilMaxY(float recoil) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("recoilMax_y"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, recoil);
            }

            auto SetRecoilMinY(float recoil) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("recoilMin_y"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, recoil);
            }

            auto SetRecoilMinX(float recoil) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("recoilMin_x"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, recoil);
            }

            auto SetRecoilProne(float recoil) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("recoilProne"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, recoil);
            }

            auto SetRecoilSprint(float recoil) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("recoilSprint"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, recoil);
            }

            auto SetRecoilSwimming(float recoil) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("recoilSwimming"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, recoil);
            }

            auto SetReloadTime(float time) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("reloadTime"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, time);
            }

            auto GetReloadTime() -> float {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("reloadTime"))->Offset();

                return drv->Read<float>((std::uint64_t) this + offset);
            }

            auto SetSpread(float spread) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("spreadAim"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, spread);
            }

            auto SetSpreadCrouch(float spread) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("spreadCrouch"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, spread);
            }

            auto SetSpreadHip(float spread) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("spreadHip"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, spread);
            }

            auto SetSpreadMidair(float spread) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("spreadMidair"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, spread);
            }

            auto SetSpreadProne(float spread) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("spreadProne"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, spread);
            }

            auto SetSpreadSprint(float spread) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("spreadSprint"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, spread);
            }

            auto SetCanAimDuringSprint(bool value) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("<canAimDuringSprint>k__BackingField"))->Offset();

                drv->Write<bool>((std::uint64_t) this + offset, value);
            }

            auto SetSpreadSwimming(float spread) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("spreadSwimming"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, spread);
            }

            auto SetAimInDuration(float duration) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("<aimInDuration>k__BackingField"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, duration);
            }

            auto SetAllowMagazineChange(bool change) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("<allowMagazineChange>k__BackingField"))->Offset();

                drv->Write<bool>((std::uint64_t) this + offset, change);
            }

            auto SetBulletGravityMultiplier(float gravity) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("<bulletGravityMultiplier>k__BackingField"))->
                            Offset();

                drv->Write<float>((std::uint64_t) this + offset, gravity);
            }

            auto SetMuzzleVelocity(float velocity) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("<muzzleVelocity>k__BackingField"))->Offset();

                drv->Write<float>((std::uint64_t) this + offset, velocity);
            }

            auto SetFireDelay(int delay) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("<fireDelay>k__BackingField"))->Offset();

                drv->Write<int>((std::uint64_t) this + offset, delay);
            }

            auto SetCanEverJam(bool change) -> void {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return;

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("<canEverJam>k__BackingField"))->Offset();

                drv->Write<bool>((std::uint64_t) this + offset, change);
            }

            [[nodiscard]] GameObject *GetProjectile() {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::gun_asset->FindField(xorstr_("_projectile"))->Offset();

                return (GameObject *) drv->Read<std::uint64_t>((std::uint64_t) this + offset);
            }
        };
    }
#endif //UNTURNED_ITEMGUNASSET_H
