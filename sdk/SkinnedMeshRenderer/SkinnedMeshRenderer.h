#ifndef UNTURNED_SKINNEDMESHRENDERER_H
#define UNTURNED_SKINNEDMESHRENDERER_H

namespace unturned::sdk {
    namespace cache {
        extern MaterialManager mmat;
    }

    class SkinnedMeshRenderer {
    public:
        static SkinnedMeshRenderer *FromAddress(std::uint64_t address) {
            return drv->Read<SkinnedMeshRenderer *>(address + 0x10);
        }

        [[nodiscard]] auto GetEnabled() -> bool {
            if (!(std::uint64_t) this)
                return false;

            return drv->Read<bool>((std::uint64_t) this + 0x1B4);
        }

        [[nodiscard]] auto GetMaterial(int index = 0) noexcept -> Material* {
            if (!(std::uint64_t)this) return nullptr;

            std::uint64_t mat_array = drv->Read<std::uint64_t>((std::uint64_t)this + 0x148);
            if (!mat_array) return nullptr;

            std::uint32_t instance_id = drv->Read<std::uint32_t>(mat_array + (4 * index));
            if (!instance_id) return nullptr;

            auto* mat = (Material*)cache::mmat.FindMaterialByInstanceID(instance_id);

            printf("[GetMaterial] id=0x%X mat=0x%llX\n", instance_id, (std::uint64_t)mat);

            if (!mat) return nullptr;

            std::uint64_t tree_root = drv->Read<std::uint64_t>((std::uint64_t)mat + 0x78);
            std::uint64_t root_node = tree_root ? drv->Read<std::uint64_t>(tree_root + 0x08) : 0;
            std::uint8_t is_nil     = root_node ? drv->Read<std::uint8_t>(root_node + 0x19) : 1;

            printf("[GetMaterial] tree_root=0x%llX root_node=0x%llX is_nil=%d\n",
                   tree_root, root_node, is_nil);

            return mat;
        }

        auto SetMaterial(std::uint32_t mat, int index = 0) noexcept
            -> void {
            if (!(std::uint64_t) this)
                return;

            std::uint64_t materialArray = drv->Read<std::uint64_t>((std::uint64_t) this + 0x148);
            if (!materialArray)
                return;

            drv->Write<std::uint32_t>(materialArray + (4 * index), mat);
        }
    };
}
#endif //UNTURNED_SKINNEDMESHRENDERER_H
