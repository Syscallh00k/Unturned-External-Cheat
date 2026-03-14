#ifndef UNTURNED_MONO_H
#define UNTURNED_MONO_H

#define OFFSET(func, type, offset) type func { return drv->Read<type>( reinterpret_cast<uintptr_t>( this ) + offset ); }

namespace unturned {
    namespace encryption {
        std::unordered_map<uintptr_t, uintptr_t> functions;

        unsigned short Utf8ToUtf16(const char *val) {
            try {
                std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> convert;
                std::u16string dest = convert.from_bytes(val);
                if (dest.empty()) return 0;
                return *reinterpret_cast<unsigned short *>(&dest[0]);
            } catch (...) {
                return 0;
            }
        }

        std::string ReadWidechar(const std::uintptr_t address, const std::size_t size) {
            const auto buffer = std::make_unique<char[]>(size);
            if (drv->debug)
                ReadProcessMemory(drv->target_module, (LPVOID) address, buffer.get(), size, nullptr);
            else
                drv->ReadMemory(address, buffer.get(), size);
            return std::string(buffer.get());
        }

        struct glist_t {
            OFFSET(Data(), uintptr_t, 0x0)
            OFFSET(Next(), uintptr_t, 0x8)
        };

        struct mono_root_domain_t {
            OFFSET(DomainAssemblies(), glist_t*, 0xA0)
            OFFSET(DomainId(), int, 0x94)
            OFFSET(JittedFunctionTable(), uintptr_t, 0x120)
        };

        struct mono_table_info_t {
            int GetRows() {
                return drv->Read<int>(reinterpret_cast<uintptr_t>(this) + 0x8) & 0xFFFFFF;
            }
        };

        struct mono_method_t {
            std::string Name() {
                uintptr_t name_ptr = drv->Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x18);
                if (!name_ptr) return {};
                auto name = ReadWidechar(name_ptr, 128);
                if (name.empty()) return {};
                if (static_cast<std::uint8_t>(name[0]) == 0xEE) {
                    char name_buff[32];
                    sprintf_s(name_buff, 32, ("\\u%04X"), Utf8ToUtf16(const_cast<char *>(name.c_str())));
                    name = name_buff;
                }
                return name;
            }
        };

        struct mono_class_field_t {
            OFFSET(Offset(), int, 0x18)

            std::string Name() {
                uintptr_t name_ptr = drv->Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x8);
                if (!name_ptr) return {};
                auto name = ReadWidechar(name_ptr, 128);
                if (name.empty()) return {};
                if (static_cast<std::uint8_t>(name[0]) == 0xEE) {
                    char name_buff[32];
                    sprintf_s(name_buff, 32, ("\\u%04X"), Utf8ToUtf16(const_cast<char *>(name.c_str())));
                    name = name_buff;
                }
                return name;
            }
        };

        struct mono_class_runtime_info_t {
            OFFSET(MaxDomain(), int, 0x0)
        };

        struct mono_vtable_t {
            uintptr_t GetStaticFieldData() {
                if (((drv->Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 48)) & 4) != 0)
                    return drv->Read<uintptr_t>(
                        reinterpret_cast<uintptr_t>(this) + 0x48 + 8 * drv->Read<int>(
                            drv->Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x0) + 0x5c));
                return 0;
            }
        };

        struct mono_class_t {
            OFFSET(NumFields(), int, 0x100)
            OFFSET(RuntimeInfo(), mono_class_runtime_info_t*, 0xD0)

            std::string Name() {
                uintptr_t name_ptr = drv->Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x48);
                if (!name_ptr) return {};
                auto name = ReadWidechar(name_ptr, 128);
                if (name.empty()) return {};
                if (static_cast<std::uint8_t>(name[0]) == 0xEE) {
                    char name_buff[32];
                    sprintf_s(name_buff, 32, ("\\u%04X"), Utf8ToUtf16(const_cast<char *>(name.c_str())));
                    name = name_buff;
                }
                return name;
            }

            std::string NamespaceName() {
                uintptr_t name_ptr = drv->Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x50);
                if (!name_ptr) return {};
                auto name = ReadWidechar(name_ptr, 128);
                if (name.empty()) return {};
                if (static_cast<std::uint8_t>(name[0]) == 0xEE) {
                    char name_buff[32];
                    sprintf_s(name_buff, 32, ("\\u%04X"), Utf8ToUtf16(const_cast<char *>(name.c_str())));
                    name = name_buff;
                }
                return name;
            }

            int GetNumMethods() {
                const auto v2 = (drv->Read<int>(reinterpret_cast<uintptr_t>(this) + 0x2a) & 7) - 1;
                switch (v2) {
                    case 0:
                    case 1: return drv->Read<int>(reinterpret_cast<uintptr_t>(this) + 0xFC);
                    case 3:
                    case 5: return 0;
                    case 4u: return drv->Read<int>(reinterpret_cast<uintptr_t>(this) + 0xF0);
                    default: break;
                }
                return 0;
            }

            mono_method_t *GetMethod(const int i) {
                return reinterpret_cast<mono_method_t *>(drv->Read<uintptr_t>(
                    drv->Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0xA0) + 0x8 * i));
            }

            mono_class_field_t *GetField(const int i) {
                return reinterpret_cast<mono_class_field_t *>(
                    drv->Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x98) + 0x20 * i);
            }

            mono_vtable_t *GetVtable(mono_root_domain_t *domain) {
                const auto runtime_info = this->RuntimeInfo();
                if (!runtime_info)
                    return nullptr;
                const auto domain_id = domain->DomainId();
                if (runtime_info->MaxDomain() < domain_id)
                    return nullptr;
                return reinterpret_cast<mono_vtable_t *>(drv->Read<uintptr_t>(
                    reinterpret_cast<uintptr_t>(runtime_info) + 8 * domain_id + 8));
            }

            mono_method_t *FindMethod(const char *method_name) {
                auto mono_ptr = uintptr_t();
                for (auto i = 0; i < this->GetNumMethods(); i++) {
                    const auto method = this->GetMethod(i);
                    if (!method) continue;
                    auto name = method->Name();
                    if (name.empty()) continue;
                    if (!strcmp(name.c_str(), method_name))
                        mono_ptr = reinterpret_cast<uintptr_t>(method);
                }
                return reinterpret_cast<mono_method_t *>(functions[mono_ptr]);
            }

            mono_class_field_t *FindField(const char *field_name) {
                for (auto i = 0; i < this->NumFields(); i++) {
                    const auto field = this->GetField(i);
                    if (!field) continue;
                    auto name = field->Name();
                    if (name.empty()) continue;
                    if (!strcmp(name.c_str(), field_name))
                        return field;
                }
                return nullptr;
            }
        };

        struct mono_hash_table_t {
            OFFSET(Size(), uint32_t, 0x18)
            OFFSET(Data(), uintptr_t, 0x20)
            OFFSET(NextValue(), void*, 0x108)
            OFFSET(KeyExtract(), unsigned int, 0x58)

            template<typename T>
            T *Lookup(void *key) {
                auto v4 = static_cast<mono_hash_table_t *>(drv->Read<void *>(
                    Data() + 0x8 * (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key)) % this->Size())));
                if (!v4)
                    return nullptr;
                while (reinterpret_cast<void *>(v4->KeyExtract()) != key) {
                    v4 = static_cast<mono_hash_table_t *>(v4->NextValue());
                    if (!v4)
                        return nullptr;
                }
                return reinterpret_cast<T *>(v4);
            }
        };

        struct mono_image_t {
            OFFSET(Flags(), int, 0x1C)

            mono_table_info_t *GetTableInfo(const int table_id) {
                if (table_id > 55)
                    return nullptr;
                return reinterpret_cast<mono_table_info_t *>(
                    reinterpret_cast<uintptr_t>(this) + 0x10 * (static_cast<int>(table_id) + 0xE));
            }

            mono_class_t *Get(const int type_id) {
                if ((this->Flags() & 0x20) != 0)
                    return nullptr;
                if ((type_id & 0xFF000000) != 0x2000000)
                    return nullptr;
                return reinterpret_cast<mono_hash_table_t *>(this + 0x4D0)->Lookup<mono_class_t>(
                    reinterpret_cast<void *>(type_id));
            }
        };

        struct mono_assembly_t {
            OFFSET(MonoImage(), mono_image_t*, 0x60)
        };

        namespace mono {
            mono_root_domain_t *GetRootDomain() {
                return reinterpret_cast<mono_root_domain_t *>(drv->Read<uintptr_t>(
                    global::process_module + offsets::mono::root_domain));
            }

            void InitFunctions() {
                const auto jitted_table = GetRootDomain()->JittedFunctionTable();
                for (auto i = 0; i < drv->Read<int>(jitted_table + 0x8); i++) {
                    const auto entry = drv->Read<uintptr_t>(jitted_table + 0x10 + i * 0x8);
                    if (!entry) continue;
                    for (auto j = 0; j < drv->Read<int>(entry + 0x4); j++) {
                        const auto function = drv->Read<uintptr_t>(entry + 0x18 + j * 0x8);
                        if (!function) continue;
                        const auto mono_ptr = drv->Read<uintptr_t>(function + 0x0);
                        const auto jitted_ptr = drv->Read<uintptr_t>(function + 0x10);
                        functions[mono_ptr] = jitted_ptr;
                    }
                }
            }

            auto FindTypeID(const std::string& type_name) -> int {
                std::uint64_t type_manager_inst = drv->Read<std::uint64_t>(global::unity_player + offsets::unity::type_manager);
                if (!type_manager_inst) return -1;

                structs::TypeManagerHashMap hm;
                drv->ReadMemory(type_manager_inst + 0x18, &hm, sizeof(hm));
                if (!hm.HashTablePtr || hm.Count == 0 || hm.Count > 2000) return -1;

                std::uint32_t cap = hm.HashMask + 1;
                for (std::uint32_t i = 0; i < cap; i++) {
                    structs::RuntimeTypeInfo entry;
                    drv->ReadMemory(hm.HashTablePtr + i * sizeof(structs::RuntimeTypeInfo), &entry, sizeof(entry));
                    if (!entry.Hash || entry.Hash == 0xFFFFFFFF) continue;
                    if (!entry.TypeNamePtr || !entry.RTTIPtr) continue;

                    std::string name = drv->ReadCharString(entry.TypeNamePtr);
                    if (name != type_name) continue;

                    structs::RTTIData rtti;
                    drv->ReadMemory(entry.RTTIPtr, &rtti, sizeof(rtti));
                    if (rtti.TypeID > 2000) continue;

                    return (int)rtti.TypeID;
                }
                return -1;
            }

            template<typename T>
            T GetStaticField(mono_class_t *klass, const char *field_name) {
                if (!klass)
                    return T{};
                const auto root_domain = GetRootDomain();
                if (!root_domain)
                    return T{};
                const auto vtable = klass->GetVtable(root_domain);
                if (!vtable)
                    return T{};
                const auto static_data = vtable->GetStaticFieldData();
                if (!static_data)
                    return T{};
                const auto field = klass->FindField(field_name);
                if (!field)
                    return T{};
                return drv->Read<T>(static_data + field->Offset());
            }

            mono_assembly_t *DomainAssemblyOpen(mono_root_domain_t *domain, const char *name) {
                auto domain_assemblies = domain->DomainAssemblies();
                if (!domain_assemblies)
                    return nullptr;

                auto data = uintptr_t();
                while (true) {
                    data = domain_assemblies->Data();
                    if (!data) continue;
                    const auto data_name = ReadWidechar(drv->Read<uintptr_t>(data + 0x10), 128);
                    if (!strcmp(data_name.c_str(), name))
                        break;
                    domain_assemblies = reinterpret_cast<glist_t *>(domain_assemblies->Next());
                    if (!domain_assemblies)
                        break;
                }

                return reinterpret_cast<mono_assembly_t *>(data);
            }

            mono_class_t *FindClass(const char *assembly_name, const char *class_name) {
                const auto root_domain = GetRootDomain();
                if (!root_domain) {
                    Log::Message(Log::LogType::Error, xorstr_("Cannot find root domain %s"), 1, 1, assembly_name);
                    return nullptr;
                }

                const auto domain_assembly = DomainAssemblyOpen(root_domain, assembly_name);
                if (!domain_assembly) {
                    Log::Message(Log::LogType::Error, xorstr_("Cannot find domain assembly %s"), 1, 1, assembly_name);
                    return nullptr;
                }

                const auto mono_image = domain_assembly->MonoImage();
                if (!mono_image) {
                    Log::Message(Log::LogType::Error, xorstr_("Cannot find mono image"));
                    return nullptr;
                }

                const auto table_info = mono_image->GetTableInfo(3);
                if (!table_info) {
                    Log::Message(Log::LogType::Error, xorstr_("Cannot find table info"));
                    return nullptr;
                }

                auto tbl = static_cast<mono_hash_table_t *>(reinterpret_cast<void *>(mono_image + 0x4D0));
                for (int i = 0; i < table_info->GetRows(); i++) {
                    const auto ptr = tbl->Lookup<mono_class_t>(reinterpret_cast<void *>(0x02000000 | i + 1));
                    if (!ptr) continue;

                    auto class_name_str = ptr->Name();
                    if (class_name_str.empty()) continue;

                    auto ns = ptr->NamespaceName();
                    auto full_name = ns.empty() ? class_name_str : ns.append(".").append(class_name_str);

                    if (!strcmp(full_name.c_str(), class_name))
                        return ptr;
                }

                return nullptr;
            }
        }
    }

    namespace classes {
        encryption::mono_class_t *level_manager;
        encryption::mono_class_t *zombie_manager;
        encryption::mono_class_t *player;
        encryption::mono_class_t *arena_player;
        encryption::mono_class_t *steam_player;
        encryption::mono_class_t *zombie;
        encryption::mono_class_t *provider;
        encryption::mono_class_t *lighting_manager;
        encryption::mono_class_t *main_camera;
        encryption::mono_class_t *player_equipment;
        encryption::mono_class_t *player_animator;
        encryption::mono_class_t *player_clothing;
        encryption::mono_class_t *player_input;
        encryption::mono_class_t *player_interact;
        encryption::mono_class_t *player_inventory;
        encryption::mono_class_t *player_life;
        encryption::mono_class_t *player_look;
        encryption::mono_class_t *player_movement;
        encryption::mono_class_t *player_skills;
        encryption::mono_class_t *player_stance;
        encryption::mono_class_t *gun_asset;
        encryption::mono_class_t *zombie_region;
        encryption::mono_class_t *steam_playerID;
        encryption::mono_class_t *character_animator;
        encryption::mono_class_t *skinned_mesh;
        encryption::mono_class_t *item_asset;
        encryption::mono_class_t *melee_asset;
        encryption::mono_class_t *weapon_asset;
        encryption::mono_class_t *item_manager;
        encryption::mono_class_t *item_region;
        encryption::mono_class_t *item_data;
        encryption::mono_class_t *item;
        encryption::mono_class_t *useable_gun;
        encryption::mono_class_t *bullet_info;
        encryption::mono_class_t *barrel_asset;
        encryption::mono_class_t *attachment;
        encryption::mono_class_t *animal_manager;
        encryption::mono_class_t *animal;
        encryption::mono_class_t *animal_asset;
        encryption::mono_class_t *steam_id;
        encryption::mono_class_t *level_lighting;
        encryption::mono_class_t *human_clothes;
        encryption::mono_class_t *highlighter_core;
    }
}

#endif //UNTURNED_MONO_H
