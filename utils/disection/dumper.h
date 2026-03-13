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
        std::string process_path = dissembler::GetProcessPath();
        if (process_path.empty() || process_path == xorstr_("INVALID"))
            return false;

        info::unity_path = std::filesystem::path(process_path).parent_path().string() + xorstr_("\\UnityPlayer.dll");

        Log::Message(Log::Information, xorstr_("UnityPlayer Path %s"), 1, 1, info::unity_path.c_str());
        Log::Message(Log::Information, xorstr_("UnityPlayer PDB Path %s"), 1, 1, info::unity_pdb.c_str());
        Log::Message(Log::Information, xorstr_("Physx PDB Path %s"), 1, 1, info::physx_pdb.c_str());

        Log::Message(Log::LogType::Information, xorstr_("Dissembling Mono Module"));
        {
            offsets::mono::root_domain = dissembler::GetRootDomain();

            if (!offsets::mono::root_domain) {
                Log::Message(Log::Error, xorstr_("Failed To Dissemble Root Domain"));
                uSleep(2000);
                return false;
            }
        }

        Log::Message(Log::LogType::Information, xorstr_("Dissembling UnityPlayer Module"));
        {
            offsets::unity::np_physx = dissembler::GetVariable(info::unity_path, info::unity_pdb,
                                                               xorstr_("physx::NpPhysics::mInstance"));
            if (!offsets::unity::np_physx) {
                Log::Message(Log::Error, xorstr_("Failed To Dissemble physx::NpPhysics::mInstance"));
                uSleep(2000);
                return false;
            }
        }

        return true;
    }
}
#endif //UNTURNED_DUMPER_H
