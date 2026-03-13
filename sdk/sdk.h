#ifndef UNTURNED_SDK_H
#define UNTURNED_SDK_H

#include "../utils/global.h"

#include "Transform/Transform.h"
#include "List/List.h"
#include "Component/Component.h"
#include "GameObject/GameObject.h"
#include "Camera/Camera.h"
#include "AnimalAsset/AnimalAsset.h"
#include "Animal/Animal.h"
#include "AnimalManager/AnimalManager.h"
#include "CSteamID/CSteamID.h"
#include "LevelLighting/LevelLighting.h"
#include "PhysX/PhysX.h"
#include "ItemAsset/ItemAsset.h"
#include "ItemWeaponAsset/ItemWeaponAsset.h"
#include "ItemMeleeAsset/ItemMeleeAsset.h"
#include "ItemBarrelAsset/ItemBarrelAsset.h"
#include "Attachments/Attachments.h"
#include "ItemGunAsset/ItemGunAsset.h"
#include "MainCamera/MainCamera.h"
#include "ZombieRegion/ZombieRegion.h"
#include "ZombieManager/ZombieManager.h"
#include "BulletInfo/BulletInfo.h"
#include "UseableGun/UseableGun.h"
#include "PlayerEquipment/PlayerEquipment.h"
#include "PlayerLook/PlayerLook.h"
#include "Item/Item.h"
#include "ItemRegion/ItemRegion.h"
#include "ItemData/ItemData.h"
#include "PlayerMovement/PlayerMovement.h"
#include "PlayerInventory/PlayerInventory.h"
#include "PlayerInput/PlayerInput.h"
#include "SkinnedMeshRenderer/SkinnedMeshRenderer.h"
#include "PlayerInteract/PlayerInteract.h"
#include "ItemManager/ItemManager.h"
#include "PlayerLife/PlayerLife.h"
#include "PlayerSkills/PlayerSkills.h"
#include "PlayerStance/PlayerStance.h"
#include "CharacterAnimator/CharacterAnimator.h"
#include "PlayerAnimator/PlayerAnimator.h"
#include "Player/Player.h"
#include "Zombie/Zombie.h"
#include "SteamPlayerID/SteamPlayerID.h"
#include "steamPlayer/SteamPlayer.h"
#include "ArenaPlayer/ArenaPlayer.h"
#include "LevelManager/LevelManager.h"
#include "Provider/Provider.h"
#include "LightingManager/LightingManager.h"

namespace unturned {
    namespace sdk {
        namespace cache {
            struct PlayerCache {
                bool valid = false;
                BoxBounds bounds;
                uVec3 base_pos;
                uVec3 head_pos;
                float distance;
                std::string username;
                int health;
                uVec3 eye_pos;
                uVec3 eye_forward;
                std::string held_item_name;
                bool visible;
            };

            struct ZombieCache {
                bool valid = false;
                BoxBounds bounds;
                float distance;
                int health;
                int max_health;
                uVec3 eye_pos;
                uVec3 eye_forward;
                uVec3 skull_pos;
                uVec3 chest_pos;
                uVec3 chest_forward;
                bool visible;
            };

            struct AnimalCache {
                bool valid = false;
                BoxBounds bounds;
                float distance;
                int health;
                std::string name;
            };

            struct ItemCache {
                bool valid = false;
                uVec2 screen;
                float distance;
                structs::ItemSorted sorted;
                ItemData *data;
            };

            SRWLOCK p_cache_mtx;
            std::vector<PlayerCache> p_cache;

            SRWLOCK z_cache_mtx;
            std::vector<ZombieCache> z_cache;

            SRWLOCK a_cache_mtx;
            std::vector<AnimalCache> a_cache;

            SRWLOCK l_cache_mtx;
            std::vector<ItemCache> l_cache;
        }

        Provider *provider = nullptr;
        LightingManager *light_manager = nullptr;
        LevelManager *level_manager = nullptr;
        ZombieManager *zombie_manager = nullptr;
        Player *local_player = nullptr;
        MainCamera *main_camera = nullptr;
        Camera *camera = nullptr;
        ItemManager *item_manager = nullptr;
        AnimalManager *animal_manager = nullptr;
        LevelLighting *level_lighting = nullptr;

        [[nodiscord]] auto InGame() -> bool {
            return sdk::provider
                   && sdk::level_manager
                   && sdk::local_player
                   && sdk::provider->IsConnected()
                   && sdk::level_manager->IsInit();
        }

        [[nodiscard]] auto Initialize() -> bool {
            using namespace encryption;

            auto GetClass = [](const char *class_name) -> encryption::mono_class_t * {
                encryption::mono_class_t *_class = encryption::mono::FindClass(xorstr_("Assembly-CSharp"), class_name);
                if (!_class) {
                    Log::Message(Log::LogType::Error, (std::string(class_name) + xorstr_(" not found")).c_str());
                    return nullptr;
                }
                return _class;
            };

            __try {
                classes::level_manager = GetClass(xorstr_("SDG.Unturned.LevelManager"));

                classes::zombie_manager = GetClass(xorstr_("SDG.Unturned.ZombieManager"));

                classes::player = GetClass(xorstr_("SDG.Unturned.Player"));

                classes::arena_player = GetClass(xorstr_("SDG.Unturned.ArenaPlayer"));

                classes::steam_player = GetClass(xorstr_("SDG.Unturned.SteamPlayer"));

                classes::zombie = GetClass(xorstr_("SDG.Unturned.Zombie"));

                classes::provider = GetClass(xorstr_("SDG.Unturned.Provider"));

                classes::lighting_manager = GetClass(xorstr_("SDG.Unturned.LightingManager"));

                classes::main_camera = GetClass(xorstr_("SDG.Unturned.MainCamera"));

                classes::player_equipment = GetClass(xorstr_("SDG.Unturned.PlayerEquipment"));

                classes::player_animator = GetClass(xorstr_("SDG.Unturned.PlayerAnimator"));

                classes::player_clothing = GetClass(xorstr_("SDG.Unturned.PlayerClothing"));

                classes::player_input = GetClass(xorstr_("SDG.Unturned.PlayerInput"));

                classes::player_interact = GetClass(xorstr_("SDG.Unturned.PlayerInteract"));

                classes::player_inventory = GetClass(xorstr_("SDG.Unturned.PlayerInventory"));

                classes::player_life = GetClass(xorstr_("SDG.Unturned.PlayerLife"));

                classes::player_look = GetClass(xorstr_("SDG.Unturned.PlayerLook"));

                classes::player_movement = GetClass(xorstr_("SDG.Unturned.PlayerMovement"));

                classes::player_skills = GetClass(xorstr_("SDG.Unturned.PlayerSkills"));

                classes::player_stance = GetClass(xorstr_("SDG.Unturned.PlayerStance"));

                classes::gun_asset = GetClass(xorstr_("SDG.Unturned.ItemGunAsset"));

                classes::zombie_region = GetClass(xorstr_("SDG.Unturned.ZombieRegion"));

                classes::steam_playerID = GetClass(xorstr_("SDG.Unturned.SteamPlayerID"));

                classes::character_animator = GetClass(xorstr_("SDG.Unturned.CharacterAnimator"));

                classes::item_asset = GetClass(xorstr_("SDG.Unturned.ItemAsset"));

                classes::melee_asset = GetClass(xorstr_("SDG.Unturned.ItemMeleeAsset"));

                classes::weapon_asset = GetClass(xorstr_("SDG.Unturned.ItemWeaponAsset"));

                classes::item_manager = GetClass(xorstr_("SDG.Unturned.ItemManager"));

                classes::item_region = GetClass(xorstr_("SDG.Unturned.ItemRegion"));

                classes::item_data = GetClass(xorstr_("SDG.Unturned.ItemData"));

                classes::item = GetClass(xorstr_("SDG.Unturned.Item"));

                classes::useable_gun = GetClass(xorstr_("SDG.Unturned.UseableGun"));

                classes::bullet_info = GetClass(xorstr_("SDG.Unturned.BulletInfo"));

                classes::barrel_asset = GetClass(xorstr_("SDG.Unturned.ItemBarrelAsset"));

                classes::attachment = GetClass(xorstr_("SDG.Unturned.Attachments"));

                classes::animal_manager = GetClass(xorstr_("SDG.Unturned.AnimalManager"));

                classes::animal = GetClass(xorstr_("SDG.Unturned.Animal"));

                classes::animal_asset = GetClass(xorstr_("SDG.Unturned.AnimalAsset"));

                classes::level_lighting = GetClass(xorstr_("SDG.Unturned.LevelLighting"));


                if (!classes::level_manager || !classes::zombie_manager || !classes::player || !classes::arena_player
                    || !classes::steam_player || !classes::zombie || !classes::provider || !classes::character_animator
                    || !classes::main_camera || !classes::player_equipment || !classes::player_animator || !
                    classes::player_clothing
                    || !classes::player_input || !classes::player_interact || !classes::player_inventory || !
                    classes::player_life
                    || !classes::player_look || !classes::player_movement || !classes::player_skills || !
                    classes::player_stance
                    || !classes::gun_asset || !classes::zombie_region || !classes::steam_playerID || !
                    classes::item_asset
                    || !classes::melee_asset || !classes::weapon_asset || !classes::item_manager || !classes::item
                    || !classes::useable_gun || !classes::bullet_info || !classes::barrel_asset || !classes::attachment
                    || !classes::animal_manager || !classes::animal || !classes::animal_asset || !
                    classes::level_lighting)
                    return false;

                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.LevelManager 0x%llx"), 1, 1,
                             classes::level_manager);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ZombieManager 0x%llx"), 1, 1,
                             classes::zombie_manager);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.Zombie 0x%llx"), 1, 1, classes::zombie);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ArenaPlayer 0x%llx"), 1, 1,
                             classes::arena_player);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.SteamPlayer 0x%llx"), 1, 1,
                             classes::steam_player);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.Provider 0x%llx"), 1, 1, classes::provider);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.LightingManager 0x%llx"), 1, 1,
                             classes::lighting_manager);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.MainCamera 0x%llx"), 1, 1,
                             classes::main_camera);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.Player 0x%llx"), 1, 1, classes::player);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerEquipment 0x%llx"), 1, 1,
                             classes::player_equipment);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerAnimator 0x%llx"), 1, 1,
                             classes::player_animator);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerClothing 0x%llx"), 1, 1,
                             classes::player_clothing);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerInput 0x%llx"), 1, 1,
                             classes::player_input);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerInteract 0x%llx"), 1, 1,
                             classes::player_interact);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerInventory 0x%llx"), 1, 1,
                             classes::player_inventory);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerLife 0x%llx"), 1, 1,
                             classes::player_life);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerLook 0x%llx"), 1, 1,
                             classes::player_look);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerMovement 0x%llx"), 1, 1,
                             classes::player_movement);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerSkills 0x%llx"), 1, 1,
                             classes::player_skills);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.PlayerStance 0x%llx"), 1, 1,
                             classes::player_stance);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ItemGunAsset 0x%llx"), 1, 1,
                             classes::gun_asset);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ZombieRegion 0x%llx"), 1, 1,
                             classes::zombie_region);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.SteamPlayerID 0x%llx"), 1, 1,
                             classes::steam_playerID);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.CharacterAnimator 0x%llx"), 1, 1,
                             classes::character_animator);

                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ItemAsset 0x%llx"), 1, 1,
                             classes::item_asset);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ItemMeleeAsset 0x%llx"), 1, 1,
                             classes::melee_asset);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ItemWeaponAsset 0x%llx"), 1, 1,
                             classes::weapon_asset);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ItemManager 0x%llx"), 1, 1,
                             classes::item_manager);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ItemRegion 0x%llx"), 1, 1,
                             classes::item_region);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ItemData 0x%llx"), 1, 1, classes::item_data);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.Item 0x%llx"), 1, 1, classes::item);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.UseableGun 0x%llx"), 1, 1,
                             classes::useable_gun);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.BulletInfo 0x%llx"), 1, 1,
                             classes::bullet_info);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.ItemBarrelAsset 0x%llx"), 1, 1,
                             classes::barrel_asset);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.Attachments 0x%llx"), 1, 1,
                             classes::attachment);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.AnimalManager 0x%llx"), 1, 1,
                             classes::animal_manager);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.Animal 0x%llx"), 1, 1,
                             classes::animal);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.AnimalAsset 0x%llx"), 1, 1,
                             classes::animal_asset);
                Log::Message(Log::LogType::SDK, xorstr_("SDG.Unturned.LevelLighting 0x%llx"), 1, 1,
                             classes::level_lighting);
            }
            __catch(std::exception & e) {
                Log::Message(Log::LogType::Error, "Exception Thrown In SDK::INIT %s", 1, 1, e.what());
            }
            return true;
        }
    }
}

#endif //UNTURNED_SDK_H
