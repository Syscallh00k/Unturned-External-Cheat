#ifndef UNTURNED_INSTANCES_H
#define UNTURNED_INSTANCES_H

namespace unturned
{
    namespace entry
    {
        namespace update
        {
            auto UpdateInstances() -> void
            {
                static bool display_once = false;

                sdk::provider = encryption::mono::GetStaticField<sdk::Provider*>(classes::provider, xorstr_("steam"));
                if (!sdk::provider) return;

                sdk::level_manager = encryption::mono::GetStaticField<sdk::LevelManager*>(
                    classes::level_manager, xorstr_("manager"));
                if (!sdk::level_manager) return;

                if (!sdk::provider->IsConnected()) return;

                sdk::light_manager = encryption::mono::GetStaticField<sdk::LightingManager*>(
                    classes::lighting_manager, xorstr_("manager"));
                if (!sdk::light_manager) return;

                sdk::zombie_manager = encryption::mono::GetStaticField<sdk::ZombieManager*>(
                    classes::zombie_manager, xorstr_("manager"));
                if (!sdk::zombie_manager) return;

                sdk::item_manager = encryption::mono::GetStaticField<sdk::ItemManager*>(
                    classes::item_manager, xorstr_("manager"));
                if (!sdk::item_manager) return;

                sdk::local_player = encryption::mono::GetStaticField<sdk::Player*>(
                    classes::player, xorstr_("_localPlayer"));
                if (!sdk::local_player) return;

                sdk::main_camera = encryption::mono::GetStaticField<sdk::MainCamera*>(
                    classes::main_camera, xorstr_("_instance"));
                if (!sdk::main_camera) return;

                sdk::animal_manager = encryption::mono::GetStaticField<sdk::AnimalManager*>(
                    classes::animal_manager, xorstr_("manager"));
                if (!sdk::main_camera) return;

                sdk::camera = sdk::main_camera->GetInstance<sdk::Camera*>();
                if (!sdk::camera) return;

                if (!display_once)
                {
                    Log::Message(Log::Cache, xorstr_("Provider Instance 0x%llx"), 1, 1, (void*)sdk::provider);
                    Log::Message(Log::Cache, xorstr_("Light Manager Instance 0x%llx"), 1, 1,
                                 (void*)sdk::light_manager);
                    Log::Message(Log::Cache, xorstr_("Level Manager Instance 0x%llx"), 1, 1,
                                 (void*)sdk::level_manager);
                    Log::Message(Log::Cache, xorstr_("Zombie Manager Instance 0x%llx"), 1, 1,
                                 (void*)sdk::zombie_manager);
                    Log::Message(Log::Cache, xorstr_("Local Player Instance 0x%llx"), 1, 1,
                                 (void*)sdk::local_player);
                    Log::Message(Log::Cache, xorstr_("Main Camera Instance 0x%llx"), 1, 1, (void*)sdk::main_camera);
                    Log::Message(Log::Cache, xorstr_("Camera Instance 0x%llx"), 1, 1, (void*)sdk::camera);
                    Log::Message(Log::Cache, xorstr_("Item Manager 0x%llx"), 1, 1, (void*)sdk::item_manager);
                    Log::Message(Log::Cache, xorstr_("Animal Manager 0x%llx"), 1, 1, (void*)sdk::animal_manager);
                    display_once = true;
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
        }
    }
}
#endif //UNTURNED_INSTANCES_H