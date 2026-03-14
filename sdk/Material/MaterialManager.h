#ifndef UNTURNED_MATERIALMANAGER_H
#define UNTURNED_MATERIALMANAGER_H

namespace unturned::sdk {
    struct MaterialManager {
        std::vector<structs::MaterialInfo> g_materials;
        std::vector<structs::MatEntry> g_ids;
        int g_currentIdx = 0;
        bool g_initialized = false;

        [[nodiscard]] auto ResolveInstanceID(std::uint32_t instanceID) noexcept
            -> std::uint64_t {
            std::uint64_t mapBase = drv->Read<std::uint64_t>(global::unity_player + offsets::unity::id_to_pointer);
            if (!mapBase) return 0;

            std::uint32_t mask = drv->Read<std::uint32_t>(mapBase + 0x08);
            std::uint64_t tablePtr = drv->Read<std::uint64_t>(mapBase);
            if (!tablePtr || !mask) return 0;

            std::uint32_t slot = instanceID & mask;
            for (std::uint32_t probe = 0; probe <= mask; probe++) {
                std::uint32_t idx = (slot + probe) & mask;
                std::uint64_t entryAddr = tablePtr + idx * 16;
                std::uint32_t storedID = drv->Read<std::uint32_t>(entryAddr);
                if (storedID == 0) return 0;
                if (storedID == instanceID)
                    return drv->Read<std::uint64_t>(entryAddr + 0x08);
            }
            return 0;
        }

        [[nodiscard]] auto FindMaterialTypeID() noexcept -> int {
            std::uint64_t type_manager_inst = drv->Read<std::uint64_t>(
                global::unity_player + offsets::unity::type_manager);
            if (!type_manager_inst) return -1;

            structs::TypeManagerHashMap hm;
            drv->ReadMemory(type_manager_inst + 0x18, &hm, sizeof(hm));
            if (!hm.HashTablePtr || hm.Count == 0 || hm.Count > 3000) return -1;

            std::uint32_t cap = hm.HashMask + 1;
            for (std::uint32_t i = 0; i < cap; i++) {
                structs::RuntimeTypeInfo entry;
                drv->ReadMemory(hm.HashTablePtr + i * sizeof(structs::RuntimeTypeInfo), &entry, sizeof(entry));
                if (!entry.Hash || entry.Hash == 0xFFFFFFFF) continue;
                if (!entry.TypeNamePtr || !entry.RTTIPtr) continue;

                char name_buf[64] = {};
                drv->ReadMemory(entry.TypeNamePtr, name_buf, 63);
                if (name_buf[0] == 0) continue;
                if (strcmp(name_buf, "Material") != 0) continue;

                structs::RTTIData rtti;
                drv->ReadMemory(entry.RTTIPtr, &rtti, sizeof(rtti));
                if (rtti.TypeID > 2000) continue;
                return (int) rtti.TypeID;
            }
            return -1;
        }

        auto FindMaterialByInstanceID(std::uint32_t target_id) -> std::uint64_t {
            std::uint64_t fast = ResolveInstanceID(target_id);
            if (fast) return fast;

            std::uint64_t type_to_obj = drv->Read<std::uint64_t>(global::unity_player + offsets::unity::type_to_object);
            if (!type_to_obj) return 0;

            int mat_type_id = FindMaterialTypeID();
            if (mat_type_id < 0) return 0;

            std::uint64_t set_addr = type_to_obj + 32ULL * mat_type_id;
            std::uint64_t root_list = drv->Read<std::uint64_t>(set_addr);
            std::uint32_t obj_count = drv->Read<std::uint32_t>(set_addr + 0x0C);

            if (!root_list || obj_count == 0 || obj_count > 50000) return 0;

            for (std::uint32_t i = 0; i < obj_count; i++) {
                std::uint32_t flags = drv->Read<std::uint32_t>(root_list + i * 16);
                if (flags >= 0xFFFFFFFE) continue;

                std::uint64_t ptr = drv->Read<std::uint64_t>(root_list + i * 16 + 0x08);
                if (!ptr) continue;

                std::uint32_t inst_id = drv->Read<std::uint32_t>(ptr + 0x08);
                if (inst_id == target_id) return ptr;
            }
            return 0;
        }

        auto Init() -> void {
            if (g_initialized) return;

            int matTypeID = FindMaterialTypeID();
            if (matTypeID < 0) {
                printf("[material_manager] FindMaterialTypeID failed\n");
                Log::Message(Log::Error, xorstr_("[Material Manager] FindMaterialTypeID Failed"));
                return;
            }

            std::uint64_t typeToObjectSet = drv->Read<std::uint64_t>(
                global::unity_player + offsets::unity::type_to_object);
            if (!typeToObjectSet) {
                Log::Message(Log::Error, xorstr_("[Material Manager] TypeToObjectSet Failed"));
                return;
            }

            std::uint64_t objectSetPtr = typeToObjectSet + (32ULL * matTypeID);
            structs::TypeObjectSet objSet;
            drv->ReadMemory(objectSetPtr, &objSet, sizeof(objSet));

            if (!objSet.ObjectCount || objSet.ObjectCount > 10000) return;

            std::unordered_set<uint32_t> seen;
            g_materials.clear();

            for (uint32_t i = 0; i < objSet.ObjectCount; i++) {
                structs::MaterialEntry entry;
                drv->ReadMemory(objSet.RootListPtr + i * sizeof(structs::MaterialEntry), &entry, sizeof(entry));

                if (!entry.MaterialObjectPtr) continue;
                if (entry.ObjectFlags >= 0xFFFFFFFE) continue;

                structs::UnityMaterial mat;
                drv->ReadMemory(entry.MaterialObjectPtr, &mat, sizeof(mat));

                if (!mat.NamePtr) continue;
                if (!seen.insert(mat.MaterialID).second) continue;

                std::string name = drv->ReadCharString(mat.NamePtr);
                if (name.empty()) continue;

                g_materials.push_back({mat.MaterialID, entry.MaterialObjectPtr, name});
            }

            g_initialized = true;
            Log::Message(Log::Success, xorstr_("[Material Manager] Loaded %zu Materials"), 1, 1, g_materials.size());
        }

        [[nodiscard]] auto FindByName(const std::string &name) noexcept
            -> structs::MaterialInfo * {
            for (auto &m: g_materials)
                if (m.name == name) return &m;
            return nullptr;
        }

        [[nodiscard]] auto FindByID(uint32_t id)
            -> structs::MaterialInfo * {
            for (auto &m: g_materials)
                if (m.id == id) return &m;
            return nullptr;
        }

        auto FindTypeID(const char *type_name) -> int {
            if (!type_name) return -1;

            std::uint64_t type_manager = drv->Read<std::uint64_t>(global::unity_player + offsets::unity::type_manager);
            if (!type_manager) return -1;

            std::uint64_t table_ptr = drv->Read<std::uint64_t>(type_manager + 0x18);
            std::uint32_t cap = drv->Read<std::uint32_t>(type_manager + 0x20) + 1;

            if (!table_ptr || cap > 4096) return -1;

            for (std::uint32_t i = 0; i < cap; i++) {
                std::uint64_t entry = table_ptr + i * 0x18;
                std::uint32_t hash = drv->Read<std::uint32_t>(entry);
                if (!hash || hash == 0xFFFFFFFF) continue;

                std::uint64_t name_ptr = drv->Read<std::uint64_t>(entry + 0x08);
                std::uint64_t rtti_ptr = drv->Read<std::uint64_t>(entry + 0x10);
                if (!name_ptr || !rtti_ptr) continue;

                char name_buf[128] = {};
                drv->ReadMemory(name_ptr, name_buf, 127);
                if (name_buf[0] == 0) continue;

                if (strcmp(name_buf, type_name) == 0) {
                    std::uint32_t type_id = drv->Read<std::uint32_t>(rtti_ptr + 0x30);
                    return (int) type_id;
                }
            }
            return -1;
        }

        [[nodiscard]] auto Update(int selection) noexcept -> std::uint64_t {
            switch (selection) {
                case structs::ChamOptions::RAINBOW: {
                    structs::MaterialInfo *mat_info = FindByName(xorstr_("Material_Rainbow"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning, xorstr_("Failed To Find Material_Rainbow"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::BLUR: {
                    structs::MaterialInfo *mat_info = FindByName(xorstr_("Hidden/Highlighted/Blur"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning, xorstr_("Failed To Find Hidden/Highlighted/Blur"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::GREENGLOW: {
                    structs::MaterialInfo *mat_info = FindByName(xorstr_("Light"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning, xorstr_("Failed To Find Light"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::WHITE: {
                    structs::MaterialInfo *mat_info = FindByName(
                        xorstr_("Hidden/TerrainEngine/Splatmap/Standard-BaseGen"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning,
                                     xorstr_("Failed To Find Hidden/TerrainEngine/Splatmap/Standard-BaseGen"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::SOULCRYSTALRED: {
                    structs::MaterialInfo *mat_info = FindByName(
                        xorstr_("SoulCrystal_Red"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning,
                                     xorstr_("Failed To Find SoulCrystal_Red"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::GHOST: {
                    structs::MaterialInfo *mat_info = FindByName(
                        xorstr_("Clouds_0"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning,
                                     xorstr_("Failed To Find Clouds_0"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::BIGBOOM: {
                    structs::MaterialInfo *mat_info = FindByName(
                        xorstr_("Boom_Big1"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning,
                                     xorstr_("Failed To Find Boom_Big1"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::GREENGLASS: {
                    structs::MaterialInfo *mat_info = FindByName(
                        xorstr_("Glass_Colors_02_D"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning,
                                     xorstr_("Failed To Find Glass_Colors_02_D"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::SKELETON: {
                    structs::MaterialInfo *mat_info = FindByName(
                        xorstr_("Fence_Fixxa"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning,
                                     xorstr_("Failed To Find Fence_Fixxa"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::ORANGEHOLO: {
                    structs::MaterialInfo *mat_info = FindByName(
                        xorstr_("Journalist_Glasses_1"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning,
                                     xorstr_("Failed To Find Journalist_Glasses_1"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::MATRIX: {
                    structs::MaterialInfo *mat_info = FindByName(
                        xorstr_("SoulCrystal_Green"));
                    if (!mat_info || !mat_info->pointer || !mat_info->id) {
                        Log::Message(Log::Warning,
                                     xorstr_("Failed To Find SoulCrystal_Green"));
                        return NULL;
                    }
                    return mat_info->id;
                }
                case structs::ChamOptions::PINK:
                    return NULL;
            }
            return NULL;
        }

        auto TintMaterial(uint64_t native_ptr, float r, float g, float b, float a = 1.f) -> void {
            if (!native_ptr) return;

            uint64_t rb_root = drv->Read<uint64_t>(native_ptr + 0x78 + 0x08);
            if (!rb_root) return;

            uint64_t node = rb_root;
            for (int depth = 0; depth < 32; depth++) {
                uint8_t is_nil = drv->Read<uint8_t>(node + 0x19);
                if (is_nil) break;

                drv->Write<float>(node + 0x20, r);
                drv->Write<float>(node + 0x24, g);
                drv->Write<float>(node + 0x28, b);
                drv->Write<float>(node + 0x2C, a);

                drv->Write<uint8_t>(native_ptr + 0xD9, 1);
                break;
            }
        }

        auto ApplyChamsByName(const std::string &name_filter, float r, float g, float b) -> void {
            for (auto &mat: g_materials) {
                if (mat.name.find(name_filter) == std::string::npos) continue;
                auto *m = (sdk::Material *) mat.pointer;
                if (!m) continue;
                m->SetColorDirect({r, g, b, 1.f});
            }
        }

        auto ApplyChamsToRenderer(std::uint64_t smr, float r, float g, float b) -> void {
            std::uint64_t mat_array = drv->Read<std::uint64_t>(smr + 0x148);
            if (!mat_array) return;

            for (int s = 0; s < 8; s++) {
                std::uint32_t id = drv->Read<std::uint32_t>(mat_array + s * 4);
                if (!id || id == 0xFFFFFFFF) break;

                std::uint64_t mat_ptr = ResolveInstanceID(id);
                if (!mat_ptr) continue;

                auto *m = (sdk::Material *) mat_ptr;
                m->SetColorDirect({r, g, b, 1.f});
            }
        }

        auto DumpOutput() -> void {
            printf(xorstr_("\n\----------MATERIAL DUMP----------\n"));
            for (auto &mat: g_materials) {
                printf(xorstr_("[%s] ID : [%p]\n"), mat.name.c_str(), mat.id);
            }
            printf(xorstr_("---------------------------------\n"));
        }
    };
}
#endif //UNTURNED_MATERIALMANAGER_H
