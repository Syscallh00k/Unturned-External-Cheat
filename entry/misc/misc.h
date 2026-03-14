#ifndef UNTURNED_MISC_H
#define UNTURNED_MISC_H

namespace unturned::misc {
    auto Update() -> void {
        if (!sdk::InGame()) return;

        sdk::PlayerAnimator *l_animator = sdk::local_player->GetAnimator();
        if (!l_animator) return;

        sdk::PlayerEquipment *equipment = sdk::local_player->GetEquipment();

        sdk::ItemGunAsset *gun = equipment->GetGunAsset();


        if (features::visuals::players::local_player::chams) {
            sdk::SkinnedMeshRenderer *ft_skin = l_animator->GetThirdRendererFirst();
            sdk::SkinnedMeshRenderer *st_skin = l_animator->GetThirdRendererSecond();

            std::uint64_t mat_id = features::visuals::players::local_player::material_id;
            ft_skin->SetMaterial(mat_id);
            st_skin->SetMaterial(mat_id);
        }


        if (features::visuals::players::local_player::weapon_chams) {
            std::vector<sdk::SkinnedMeshRenderer *> f_list = equipment->GetFirstModel().FindComponentsByName<
                sdk::SkinnedMeshRenderer *>(xorstr_("MeshRenderer"));
            std::vector<sdk::SkinnedMeshRenderer *> t_list = equipment->GetThirdModel().FindComponentsByName<
                sdk::SkinnedMeshRenderer *>(xorstr_("MeshRenderer"));

            std::uint64_t mat_id = features::visuals::players::local_player::weapon_material_id;


            for (const auto &renderer: f_list) {
                renderer->SetMaterial(mat_id);
            }

            for (const auto &renderer: t_list) {
                renderer->SetMaterial(mat_id);
            }
        }


        sdk::PlayerLook *l_look = sdk::local_player->GetLook();
        if (!l_look) return;

        if (features::misc::no_scopesway)
            l_animator->SetScopeSway(uVec3(0, 0, 0));
        if (features::misc::fov_changer)
            l_look->SetFOV(features::misc::fov_value);

        if (features::visuals::players::local_player::hand_chams) {
            sdk::SkinnedMeshRenderer *f_skin = l_animator->GetFirstRenderer();
            f_skin->SetMaterial(features::visuals::players::local_player::hand_material_id);
        }

        if (features::misc::free_cam)
            l_look->SetFreecam(GetAsyncKeyState(0x06) != 0);

        if (equipment) {
            sdk::UseableGun *useable_gun = equipment->GetUseableGun();

            if (useable_gun) {
                if (features::misc::high_accuracy) {
                    useable_gun->SetAimAccuracy(999999);
                    useable_gun->SetSteadyAccuracy(999999);
                    useable_gun->SetMaxAimAccuracy(999999);
                }

                if (features::misc::no_spread)
                    useable_gun->SetSwayTime(0.0f);

                if (features::misc::no_gun_restraints)
                    useable_gun->SetIsSprinting(false);
            }

            if (gun) {
                if (features::misc::no_recoil) {
                    gun->SetRecoilCrouch(0.0f);
                    gun->SetRecoilMaxX(0.0f);
                    gun->SetRecoilMaxY(0.0f);
                    gun->SetRecoilMinX(0.0f);
                    gun->SetRecoilMinY(0.0f);
                    gun->SetRecoilProne(0.0f);
                    gun->SetRecoilSprint(0.0f);
                    gun->SetRecoilSwimming(0.0f);
                }

                if (features::misc::no_spread) {
                    gun->SetSpread(0.0f);
                    gun->SetSpreadCrouch(0.0f);
                    gun->SetSpreadHip(0.0f);
                    gun->SetSpreadMidair(0.0f);
                    gun->SetSpreadProne(0.0f);
                    gun->SetSpreadSwimming(0.0f);
                }

                if (features::misc::instant_hit) {
                    gun->SetBulletGravityMultiplier(0.0f);
                    gun->SetMuzzleVelocity(FLT_MAX);
                }

                if (features::misc::no_jam)
                    gun->SetCanEverJam(false);

                if (features::misc::no_firedelay)
                    gun->SetFireDelay(0.0f);

                if (features::misc::fast_shot)
                    gun->SetFireRate(0);

                if (features::misc::instant_aim)
                    gun->SetAimInDuration(0.0f);

                if (features::misc::no_gun_restraints) {
                    gun->SetCanAimDuringSprint(true);
                    gun->SetAllowMagazineChange(true);
                    gun->SetAllowFleshFx(true);
                    gun->SetRange(FLT_MAX);
                }
            }
        }

        sdk::PlayerLife *l_life = sdk::local_player->GetLife();
        if (l_life && features::misc::infinite_stamina)
            l_life->SetStamina(100);

        if (sdk::light_manager) {
            if (features::misc::time_changer)
                sdk::light_manager->SetTime(features::misc::time);

            if (features::misc::remove_snow)
                sdk::light_manager->SetSnowDuration(0.0f);

            if (features::misc::remove_rain)
                sdk::light_manager->SetRainDuration(0.0f);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

#endif //UNTURNED_MISC_H
