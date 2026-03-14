#ifndef UNTURNED_DUMPER_H
#define UNTURNED_DUMPER_H

namespace unturned::dumper {
    namespace info {
        std::string unity_path;
        std::string unity_pdb = xorstr_("L:\\Current Projects\\Unturned\\pdbs\\UnityPlayer.pdb");
        std::string physx_pdb = xorstr_("L:\\Current Projects\\Unturned\\pdbs\\PhysX.pdb");
    }

    [[nodiscard]] auto DumpProcess() noexcept
        -> bool {
        std::string process_path = disassembler::GetProcessPath();
        if (process_path.empty() || process_path == xorstr_("INVALID"))
            return false;

        info::unity_path = std::filesystem::path(process_path).parent_path().string() + xorstr_("\\UnityPlayer.dll");

        Log::Message(Log::Information, xorstr_("UnityPlayer Path %s"), 1, 1, info::unity_path.c_str());
        Log::Message(Log::Information, xorstr_("UnityPlayer PDB Path %s"), 1, 1, info::unity_pdb.c_str());
        Log::Message(Log::Information, xorstr_("Physx PDB Path %s"), 1, 1, info::physx_pdb.c_str());

        Log::Message(Log::LogType::Information, xorstr_("Dissembling Mono Module"));
        {
            offsets::mono::root_domain = disassembler::GetRootDomain();

            if (!offsets::mono::root_domain) {
                Log::Message(Log::Error, xorstr_("Failed To Dissemble Root Domain"));
                uSleep(2000);
                return false;
            }
        }

        Log::Message(Log::LogType::Information, xorstr_("Dissembling UnityPlayer Module"));
        {
            offsets::unity::np_physx = disassembler::GetVariable(info::unity_path, info::unity_pdb,
                                                                 xorstr_("physx::NpPhysics::mInstance"));
            Log::Message(Log::Normal, xorstr_("physx::NpPhysics::mInstance 0x%p"), offsets::unity::np_physx);

            offsets::unity::gRendererUpdateManager = disassembler::GetVariable(info::unity_path, info::unity_pdb,
                                                                               xorstr_("gRendererUpdateManager"));
            Log::Message(Log::Normal, xorstr_("gRendererUpdateManager 0x%llx"), 1, 1,
                         offsets::unity::gRendererUpdateManager);

            offsets::unity::skinned_instance = disassembler::GetVariable(info::unity_path, info::unity_pdb,
                                                                         xorstr_(
                                                                             "SkinnedMeshRendererManager::s_Instance"));
            Log::Message(Log::Normal, xorstr_("SkinnedMeshRendererManager::s_Instance 0x%llx"), 1, 1,
                         (unsigned long long) offsets::unity::skinned_instance);

            offsets::unity::type_manager = disassembler::GetVariable(info::unity_path, info::unity_pdb,
                                                                     xorstr_("TypeManager::ms_Instance"));
            Log::Message(Log::Normal, xorstr_("TypeManager::ms_Instance 0x%llx"), 1, 1,
                         (unsigned long long) offsets::unity::type_manager);

            offsets::unity::type_to_object = disassembler::GetVariable(info::unity_path, info::unity_pdb,
                                                                       xorstr_("Object::ms_TypeToObjectSet"));
            Log::Message(Log::Normal, xorstr_("Object::ms_TypeToObjectSet 0x%llx"), 1, 1,
                         (unsigned long long) offsets::unity::type_to_object);

            offsets::unity::id_to_pointer = disassembler::GetVariable(info::unity_path, info::unity_pdb,
                                                                    xorstr_("Object::ms_IDToPointer"));
            Log::Message(Log::Normal, xorstr_("Object::ms_IDToPointer 0x%llx"), 1, 1,
                         (unsigned long long) offsets::unity::id_to_pointer);

            offsets::unity::game_manager = disassembler::GetVariable(info::unity_path, info::unity_pdb,
                                                                     xorstr_("GameObjectManager::s_Instance"));
            Log::Message(Log::Normal, xorstr_("GameObjectManager::s_Instance 0x%llx"), 1, 1,
                         (unsigned long long) offsets::unity::game_manager);
        }

        return true;
    }
}
#endif //UNTURNED_DUMPER_H
