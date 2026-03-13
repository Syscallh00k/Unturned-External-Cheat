#ifndef UNTURNED_GAMEOBJECT_H
#define UNTURNED_GAMEOBJECT_H

namespace unturned::sdk {
    class GameObject final {
    public:
        [[nodiscard]] auto GetTransform() -> TransformInternal {
            if (!(std::uint64_t) this)
                return 0;

            std::uint64_t componenet_array = drv->Read<std::uint64_t>((std::uint64_t) this + 0x30);
            if (!componenet_array)
                return 0;

            std::uint64_t transform_component = drv->Read<std::uint64_t>(componenet_array + 0x8);

            return TransformInternal(drv->Read<std::uint64_t>(transform_component + 0x38));
        }

        [[nodiscard]] auto get_components() -> std::vector<Component *> {
            if (!(std::uint64_t) this)
                return std::vector<Component *>();

            std::vector<Component *> ret_list{};
            auto comp_list = drv->Read<uintptr_t>((std::uint64_t) this + 0x30);

            for (unsigned int i = 0x8; i < 0x100; i = i + 0x10) {
                auto component = drv->Read<uintptr_t>(comp_list + i);

                if (!component)
                    continue;

                ret_list.push_back((Component *) component);
            }

            return ret_list;
        }
    };
}
#endif //UNTURNED_GAMEOBJECT_H
