#ifndef UNTURNED_INSTANCES_H
#define UNTURNED_INSTANCES_H

namespace unturned::entry::update {
    auto UpdateInstances() -> void {
        sdk::provider = encryption::mono::GetStaticField<sdk::Provider *>(classes::provider, xorstr_("steam"));
        if (!sdk::provider) return;

        sdk::level_manager = encryption::mono::GetStaticField<sdk::LevelManager *>(
            classes::level_manager, xorstr_("manager"));
        if (!sdk::level_manager) return;

        if (!sdk::provider->IsConnected()) return;

        sdk::light_manager = encryption::mono::GetStaticField<sdk::LightingManager *>(
            classes::lighting_manager, xorstr_("manager"));
        if (!sdk::light_manager) return;

        sdk::zombie_manager = encryption::mono::GetStaticField<sdk::ZombieManager *>(
            classes::zombie_manager, xorstr_("manager"));
        if (!sdk::zombie_manager) return;

        sdk::item_manager = encryption::mono::GetStaticField<sdk::ItemManager *>(
            classes::item_manager, xorstr_("manager"));
        if (!sdk::item_manager) return;

        sdk::local_player = encryption::mono::GetStaticField<sdk::Player *>(
            classes::player, xorstr_("_localPlayer"));
        if (!sdk::local_player) return;

        sdk::main_camera = encryption::mono::GetStaticField<sdk::MainCamera *>(
            classes::main_camera, xorstr_("_instance"));
        if (!sdk::main_camera) return;

        sdk::animal_manager = encryption::mono::GetStaticField<sdk::AnimalManager *>(
            classes::animal_manager, xorstr_("manager"));
        if (!sdk::main_camera) return;

        sdk::camera = sdk::main_camera->GetInstance<sdk::Camera *>();
        if (!sdk::camera) return;

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
#endif //UNTURNED_INSTANCES_H
