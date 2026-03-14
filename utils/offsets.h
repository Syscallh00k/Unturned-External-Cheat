#ifndef UNTURNED_OFFSETS_H
#define UNTURNED_OFFSETS_H

namespace unturned::offsets {
    namespace mono {
        std::uint64_t root_domain = NULL;
    }

    namespace unity {
        //https://github.com/NVIDIA-Omniverse/PhysX/blob/09ff24f3279b735e672ff27b155cbf49f6296f4d/physx/source/physx/src/NpPhysics.cpp#L93
        //"Scale invalid.\n"
        std::uint64_t np_physx = NULL;
        std::uint64_t gRendererUpdateManager = NULL;
        std::uint64_t skinned_instance = NULL;
        std::uint64_t type_manager = NULL;
        std::uint64_t type_to_object = NULL;
        std::uint64_t id_to_pointer = NULL;
        std::uint64_t game_manager = NULL;
    }
}
#endif //UNTURNED_OFFSETS_H
