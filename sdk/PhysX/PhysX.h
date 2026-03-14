#ifndef UNTURNED_PHYSX_H
#define UNTURNED_PHYSX_H


namespace unturned::sdk::physx {
    enum class PxConcreteType : uint16_t {
        eUNDEFINED,
        eHEIGHTFIELD, eCONVEX_MESH, eTRIANGLE_MESH_BVH33, eTRIANGLE_MESH_BVH34, eCLOTH_FABRIC,
        eRIGID_DYNAMIC, eRIGID_STATIC, eSHAPE, eMATERIAL, eCONSTRAINT, eCLOTH,
        ePARTICLE_SYSTEM, ePARTICLE_FLUID, eAGGREGATE, eARTICULATION,
        eARTICULATION_LINK, eARTICULATION_JOINT, ePRUNING_STRUCTURE,
        ePHYSX_CORE_COUNT,
        eFIRST_PHYSX_EXTENSION = 256,
        eFIRST_VEHICLE_EXTENSION = 512,
        eFIRST_USER_EXTENSION = 1024
    };

    enum class PxBaseFlag : uint16_t {
        eOWNS_MEMORY = (1 << 0),
        eIS_RELEASABLE = (1 << 1)
    };

    enum class PxRigidBodyFlag : uint8_t {
        eKINEMATIC = (1 << 0),
        eUSE_KINEMATIC_TARGET_FOR_SCENE_QUERIES = (1 << 1),
        eENABLE_CCD = (1 << 2),
        eENABLE_CCD_FRICTION = (1 << 3),
        eENABLE_POSE_INTEGRATION_PREVIEW = (1 << 4),
        eENABLE_SPECULATIVE_CCD = (1 << 5),
        eENABLE_CCD_MAX_CONTACT_IMPULSE = (1 << 6)
    };

    enum class PxRigidDynamicLockFlags : uint16_t {
        eLOCK_LINEAR_X = (1 << 0), eLOCK_LINEAR_Y = (1 << 1), eLOCK_LINEAR_Z = (1 << 2),
        eLOCK_ANGULAR_X = (1 << 3), eLOCK_ANGULAR_Y = (1 << 4), eLOCK_ANGULAR_Z = (1 << 5)
    };

    enum class PxGeometryType : int32_t {
        eSPHERE = 0, ePLANE = 1, eCAPSULE = 2, eBOX = 3,
        eCONVEXMESH = 4, eTRIANGLEMESH = 5, eHEIGHTFIELD = 6,
        eGEOMETRY_COUNT,
        eINVALID = -1
    };

    enum class ColliderTag : uint8_t {
        Unknown = 0,
        Building,
        Prop,
        Vehicle,
        Character,
        Terrain,
        Foliage,
    };

    template<typename T>
    struct array_t {
        T **data{};
        uint32_t size{};
        uint32_t capacity{};
    };

    struct triangle_t {
        uVec3 v0, v1, v2;

        [[nodiscard]] __forceinline auto Center() const noexcept -> uVec3 {
            return {
                (v0.x + v1.x + v2.x) * 0.333333f,
                (v0.y + v1.y + v2.y) * 0.333333f,
                (v0.z + v1.z + v2.z) * 0.333333f
            };
        }
    };

    struct aabb_t {
        uVec3 min{FLT_MAX, FLT_MAX, FLT_MAX};
        uVec3 max{-FLT_MAX, -FLT_MAX, -FLT_MAX};

        __forceinline auto Expand(const uVec3 &p) noexcept -> void {
            min.x = std::min(min.x, p.x);
            min.y = std::min(min.y, p.y);
            min.z = std::min(min.z, p.z);
            max.x = std::max(max.x, p.x);
            max.y = std::max(max.y, p.y);
            max.z = std::max(max.z, p.z);
        }

        [[nodiscard]] __forceinline auto Intersects(const uVec3 &o, const uVec3 &d,
                                                    float &tmin_out, float &tmax_out) const noexcept -> bool {
            float tmin = 0.f, tmax = FLT_MAX;
            const float *os = &o.x, *ds = &d.x, *mns = &min.x, *mxs = &max.x;
            for (int i = 0; i < 3; ++i) {
                float inv = 1.f / ds[i];
                float t0 = (mns[i] - os[i]) * inv, t1 = (mxs[i] - os[i]) * inv;
                if (inv < 0.f) std::swap(t0, t1);
                tmin = t0 > tmin ? t0 : tmin;
                tmax = t1 < tmax ? t1 : tmax;
                if (tmax <= tmin) return false;
            }
            tmin_out = tmin;
            tmax_out = tmax;
            return true;
        }

        [[nodiscard]] __forceinline auto LongestAxis() const noexcept -> int {
            const uVec3 e = max - min;
            return (e.x > e.y && e.x > e.z) ? 0 : (e.y > e.z ? 1 : 2);
        }
    };

    struct px_matrix_3x3_t {
        uVec3 col0{}, col1{}, col2{};

        px_matrix_3x3_t() = default;

        explicit px_matrix_3x3_t(const uVec4 &q) noexcept {
            const float x = q.x, y = q.y, z = q.z, w = q.w;
            const float x2 = x + x, y2 = y + y, z2 = z + z;
            const float xx = x2 * x, yy = y2 * y, zz = z2 * z, xy = x2 * y,
                    xz = x2 * z, xw = x2 * w, yz = y2 * z, yw = y2 * w, zw = z2 * w;
            col0 = {1.f - yy - zz, xy + zw, xz - yw};
            col1 = {xy - zw, 1.f - xx - zz, yz + xw};
            col2 = {xz + yw, yz - xw, 1.f - xx - yy};
        }

        px_matrix_3x3_t(const uVec3 &c0, const uVec3 &c1, const uVec3 &c2) noexcept
            : col0(c0), col1(c1), col2(c2) {
        }

        [[nodiscard]] __forceinline auto Transposed() const noexcept -> px_matrix_3x3_t {
            return {{col0.x, col1.x, col2.x}, {col0.y, col1.y, col2.y}, {col0.z, col1.z, col2.z}};
        }

        [[nodiscard]] __forceinline auto Transform(const uVec3 &v) const noexcept -> uVec3 {
            return col0 * v.x + col1 * v.y + col2 * v.z;
        }

        [[nodiscard]] __forceinline auto operator*(const px_matrix_3x3_t &o) const noexcept -> px_matrix_3x3_t {
            return {Transform(o.col0), Transform(o.col1), Transform(o.col2)};
        }

        [[nodiscard]] __forceinline auto operator*(const uVec3 &v) const noexcept -> uVec3 {
            return Transform(v);
        }
    };

    struct px_mesh_scale_t {
        uVec3 scale{1.f, 1.f, 1.f};
        uVec4 rotation{};

        px_mesh_scale_t() = default;

        explicit px_mesh_scale_t(float r) noexcept : scale(r, r, r) {
        }

        explicit px_mesh_scale_t(const uVec3 &s) noexcept : scale(s) {
        }

        px_mesh_scale_t(const uVec3 &s, const uVec4 &r) noexcept : scale(s), rotation(r) {
        }

        [[nodiscard]] __forceinline auto ToMat33() const noexcept -> px_matrix_3x3_t {
            px_matrix_3x3_t rot(rotation), t = rot.Transposed();
            t.col0 = {t.col0.x * scale.x, t.col0.y * scale.x, t.col0.z * scale.x};
            t.col1 = {t.col1.x * scale.y, t.col1.y * scale.y, t.col1.z * scale.y};
            t.col2 = {t.col2.x * scale.z, t.col2.y * scale.z, t.col2.z * scale.z};
            return t * rot;
        }
    };

    struct px_transform_t {
        uVec4 rotation{};
        uVec3 position{};

        px_transform_t() = default;

        px_transform_t(const uVec4 &r, const uVec3 &p) noexcept : rotation(r), position(p) {
        }

        [[nodiscard]] __forceinline auto operator*(const px_transform_t &src) const noexcept -> px_transform_t {
            return {rotation * src.rotation, rotation.rotate(src.position) + position};
        }

        [[nodiscard]] __forceinline auto Inversed() const noexcept -> px_transform_t {
            const uVec4 inv = rotation.conjugate();
            return {inv, inv.rotateInv(-position)};
        }

        [[nodiscard]] __forceinline auto TransformPoint(const uVec3 &p) const noexcept -> uVec3 {
            return rotation.rotate(p) + position;
        }

        [[nodiscard]] __forceinline auto InvTransformPoint(const uVec3 &p) const noexcept -> uVec3 {
            return rotation.rotateInv(p - position);
        }

        [[nodiscard]] __forceinline auto TransformDir(const uVec3 &d) const noexcept -> uVec3 {
            return rotation.rotate(d);
        }

        [[nodiscard]] __forceinline auto InvTransformDir(const uVec3 &d) const noexcept -> uVec3 {
            return rotation.rotateInv(d);
        }

        [[nodiscard]] __forceinline auto InvTransform(const uVec3 &p) const noexcept -> uVec3 {
            return rotation.rotateInv(p - position);
        }

        [[nodiscard]] __forceinline auto Rotate(const uVec3 &d) const noexcept -> uVec3 { return rotation.rotate(d); }

        [[nodiscard]] __forceinline auto GetInverse() const noexcept -> px_transform_t { return Inversed(); }
        [[nodiscard]] __forceinline auto getInverse() const noexcept -> px_transform_t { return Inversed(); }

        [[nodiscard]] __forceinline auto InverseTransform(const uVec3 &p) const noexcept -> uVec3 {
            return InvTransform(p);
        }

        [[nodiscard]] __forceinline auto InverseTransformDirection(const uVec3 &d) const noexcept -> uVec3 {
            return InvTransformDir(d);
        }
    };

    struct pxs_rigid_core_t {
        alignas(16) px_transform_t body_to_world{};
        PxRigidBodyFlag flags{};
        uint8_t idt_body_to_actor{};
        uint16_t solver_iteration_counts{};
    };

    struct pxs_body_core_t : pxs_rigid_core_t {
        alignas(16) px_transform_t body_to_actor{};
        float ccd_advance_coefficient{};
        uVec3 linear_velocity{};
        float max_pen_bias{};
        uVec3 angular_velocity{};
        float contact_report_threshold{};
        float max_angular_velocity_sq{}, max_linear_velocity_sq{};
        float linear_damping{}, angular_damping{};
        uVec3 inverse_inertia{};
        float inverse_mass{};
        float max_contact_impulse{}, sleep_threshold{}, freeze_threshold{}, wake_counter{};
        float solver_wake_counter{};
        uint32_t num_counted_interactions{}, num_body_interactions{};
        uint16_t is_fast_moving{};
        PxRigidDynamicLockFlags lock_flags{};
    };

    struct rigid_core_t {
        char pad[0x10]{};
    };

    struct body_core_t : rigid_core_t {
        alignas(16) pxs_body_core_t core{};
        void *sim_state_data{};
    };

    struct body_t {
        uintptr_t scene{};
        uintptr_t control_state{};
        uintptr_t stream_ptr{};
        body_core_t body_core{};
        alignas(16) px_transform_t buffered_body2world{};
        uVec3 buffered_lin_velocity{};
        uVec3 buffered_ang_velocity{};
        float buffered_wake_counter{};
        uint32_t buffered_is_sleeping{};
        uint32_t body_buffer_flags{};
    };

    struct filter_data_t {
        uint32_t word0{}, word1{}, word2{}, word3{};
    };

    struct px_geometry_t {
        PxGeometryType type{};
    };

    struct px_box_geometry_t : px_geometry_t {
        uVec3 half_extents{};

        [[nodiscard]] auto Valid() const noexcept -> bool {
            return type == PxGeometryType::eBOX &&
                   half_extents.x > 0.f && half_extents.y > 0.f && half_extents.z > 0.f;
        }
    };

    struct px_sphere_geometry_t : px_geometry_t {
        float radius{};

        [[nodiscard]] auto Valid() const noexcept -> bool {
            return type == PxGeometryType::eSPHERE && radius > 0.f;
        }
    };

    struct px_capsule_geometry_t : px_geometry_t {
        float radius{}, half_height{};

        [[nodiscard]] auto Valid() const noexcept -> bool {
            return type == PxGeometryType::eCAPSULE && radius > 0.f && half_height > 0.f;
        }
    };

    struct px_triangle_mesh_geometry_t : px_geometry_t {
        px_mesh_scale_t scale{};
        uint8_t mesh_flags{};
        uint8_t pad0[3]{};
        uint32_t pad1{};
        uint32_t pad2{};
        uint32_t pad3{};
        uintptr_t mesh_ptr{};
    };

    // PxHeightFieldGeometry (+PxHeightFieldGeometryLL overlay)
    // +0x00 type (PxGeometryType)
    // +0x04 pad
    // +0x08 heightField ptr  (PxHeightField*)
    // +0x10 heightScale
    // +0x14 rowScale
    // +0x18 columnScale
    // +0x1C heightFieldFlags / pad
    // +0x20 heightFieldData  (Gu::HeightFieldData*) — from PxHeightFieldGeometryLL
    struct px_heightfield_geometry_t : px_geometry_t {
        uint8_t pad0[4]{};
        uintptr_t hf_ptr{}; // +0x08  PxHeightField*
        float height_scale{}; // +0x10
        float row_scale{}; // +0x14
        float column_scale{}; // +0x18
        uint8_t hf_flags{};
        uint8_t pad1[3]{};
        uintptr_t hf_data_ptr{}; // +0x20  Gu::HeightFieldData*
    };

    // Gu::HeightFieldData layout (sizeof=0x48)
    // +0x00  mAABB  (CenterExtents, 0x18 bytes)
    // +0x18  rows
    // +0x1C  columns
    // +0x20  rowLimit
    // +0x24  colLimit
    // +0x28  nbColumns (float)
    // +0x2C  pad
    // +0x30  samples ptr
    struct heightfield_data_t {
        uint8_t aabb[0x18]{};
        uint32_t nb_rows{};
        uint32_t nb_columns{};
        float row_limit{};
        float col_limit{};
        float nb_columns_f{};
        uint8_t pad[4]{};
        uintptr_t samples_ptr{}; // +0x30
    };

    // PxHeightFieldSample (sizeof=0x4)
    struct heightfield_sample_t {
        int16_t height{};
        uint8_t mat0{};
        uint8_t mat1{};
    };

    struct geometry_union_t {
        union {
            void *alignment;
            uint8_t box[16], sphere[8], capsule[12], plane[4];
            uint8_t convex[64], mesh[80], heightfield[56], invalid[4];
        } geom;

        [[nodiscard]] __forceinline auto GetGeometry() const noexcept -> const px_geometry_t & {
            return reinterpret_cast<const px_geometry_t &>(geom);
        }

        [[nodiscard]] __forceinline auto GetType() const noexcept -> PxGeometryType {
            const auto t = GetGeometry().type;
            return (t < PxGeometryType::eSPHERE || t > PxGeometryType::eHEIGHTFIELD)
                       ? PxGeometryType::eINVALID
                       : t;
        }
    };

    struct px_shape_core_t {
        alignas(16) px_transform_t transform{};
        float contact_offset{};
        uint8_t shape_flags{};
        uint8_t owns_material_idx_memory{};
        uint16_t material_index{};
        uint32_t pad{};
        geometry_union_t geometry{};
    };

    struct shape_core_t {
        filter_data_t query_filter_data{};
        filter_data_t simulation_filter_data{};
        alignas(16) px_shape_core_t core{};

        [[nodiscard]] __forceinline auto GetGeometryType() const noexcept -> PxGeometryType {
            return core.geometry.GetType();
        }

        [[nodiscard]] __forceinline auto GetShape2Actor() const noexcept -> const px_transform_t & {
            return core.transform;
        }
    };

    struct shape_t {
        uintptr_t scene{};
        uintptr_t control_state{};
        uintptr_t stream_ptr{};
        shape_core_t shape_core{};
    };

    struct ptr_table_t {
        union {
            void *single;
            void **list;
        };

        uint16_t count{};
        bool owns_memory{};
        bool buffer_used{};

        [[nodiscard]] __forceinline auto GetCount() const noexcept -> uint32_t { return count; }
        [[nodiscard]] __forceinline auto GetPtrs() noexcept -> void ** { return count == 1 ? &single : list; }

        [[nodiscard]] __forceinline auto GetPtrs() const noexcept -> void *const* {
            return count == 1 ? &single : list;
        }
    };

    struct px_actor_t {
        char pad[0x8]{};
        PxConcreteType type{};
        PxBaseFlag base_flags{};
        uintptr_t user_data{};
    };

    struct pruning_structure_t {
        char pad[0x8]{};
        PxConcreteType type{};
        PxBaseFlag base_flags{};
        uint32_t nb_nodes[2]{};
        void *aabb_tree_nodes[2]{};
        uint32_t nb_objects[2]{};
        uint32_t *aabb_tree_indices[2]{};
        uint32_t nb_actors{};
        px_actor_t **actors{};
        bool valid{};
    };

    struct np_shape_manager_t {
        ptr_table_t shapes{}, scene_query_data{};
        pruning_structure_t *pruning_structure{};
    };

    struct px_rigid_actor_t : px_actor_t {
        const char *name{};
        void *connector_array{};
        np_shape_manager_t shape_manager{};
        uint32_t index{};
    };

    struct np_shape_t : px_actor_t {
        static constexpr int32_t EXCLUSIVE_MASK = 0x80000000;
        static constexpr int32_t ACTOR_COUNT_MASK = 0x7fffffff;

        uintptr_t ref_countable{};
        int32_t ref_count{};
        uint32_t pad{};
        px_rigid_actor_t *actor{};
        shape_t shape{};
        const char *name{};
        int32_t exclusive_and_actor_count{};

        [[nodiscard]] auto GetLocalPose() const noexcept -> px_transform_t {
            if (shape.control_state & 4)
                return drv->Read<px_transform_t>(shape.stream_ptr);
            return shape.shape_core.core.transform;
        }

        [[nodiscard]] auto GetGeometryType() const noexcept -> PxGeometryType {
            return shape.shape_core.GetGeometryType();
        }
    };

    struct np_rigid_static_t : px_rigid_actor_t {
        char pad2[0x08]{};
        body_t rigid_static{};

        [[nodiscard]] auto GetGlobalPose() const noexcept -> px_transform_t {
            if (rigid_static.control_state & 0x40)
                return drv->Read<px_transform_t>(rigid_static.stream_ptr + 0xB0);
            return rigid_static.body_core.core.body_to_world;
        }
    };

    struct np_rigid_dynamic_t : px_rigid_actor_t {
        char pad2[0x08]{};
        body_t body{};
    };

    struct np_scene_t {
        char pad[0x23C8]{};
        uintptr_t rigid_actor_data{};
        uint32_t pad2{};
        uint32_t rigid_actor_count{};
        uint32_t rigid_actor_cap{};
    };

    struct np_physics_t {
        uintptr_t vftable{};
        uintptr_t scene_data{};
        uint32_t scene_count{};
    };

    struct triangle_mesh_t {
        char pad[0x8]{};
        uint16_t type{};
        uint16_t base_flags{};
        char pad_b[0x4]{};
        uintptr_t ref_countable_vfptr{};
        int64_t ref_count{};
        uint32_t nb_vertices{};
        uint32_t nb_triangles{};
        uVec3 *vertices{};
        void *triangles{};
        uVec3 aabb_center{};
        uVec3 aabb_extents{};
    };

    struct bvh_node_t {
        aabb_t bounds{};
        std::vector<std::size_t> triangle_indices{};
        std::unique_ptr<bvh_node_t> left{}, right{};
    };

    struct collider_info_t {
        px_transform_t world_transform{};
        px_transform_t actor_transform{};
        PxGeometryType type{PxGeometryType::eINVALID};
        uVec3 half_extents{};
        float radius{};
        float half_height{};
    };

    struct actor_info_t : collider_info_t {
        std::vector<triangle_t> triangles{};
        aabb_t bounds{};
        std::unique_ptr<bvh_node_t> bvh_root{};
        bool is_static{false};
        bool is_terrain{false};
        bool blocks_visibility{true};
        ColliderTag tag{ColliderTag::Unknown};
    };

    struct physx_hit_t {
        collider_info_t collider{};
        uVec3 point{}, normal{};
        float distance{};
        bool did_hit{};
    };

    struct sniper_lane_t {
        uVec3 direction{};
        float clear_distance{};
        uVec3 end_point{};
    };

    static constexpr float SOLID_MAX_EXTENT = 20.f;

    static std::mutex g_actors_mutex;
    static std::shared_ptr<std::vector<actor_info_t> > g_static_actors;
    static std::shared_ptr<std::vector<actor_info_t> > g_dynamic_actors;
    static std::atomic<bool> g_statics_built{false};

    [[nodiscard]] auto IsSolidCollider(const actor_info_t &actor) noexcept -> bool {
        switch (actor.type) {
            case PxGeometryType::eBOX:
                return actor.half_extents.x < SOLID_MAX_EXTENT
                       && actor.half_extents.y < SOLID_MAX_EXTENT
                       && actor.half_extents.z < SOLID_MAX_EXTENT;
            case PxGeometryType::eSPHERE:
                return actor.radius < SOLID_MAX_EXTENT;
            case PxGeometryType::eCAPSULE:
                return actor.radius < SOLID_MAX_EXTENT && actor.half_height < SOLID_MAX_EXTENT;
            case PxGeometryType::eTRIANGLEMESH:
                return true;
            case PxGeometryType::eHEIGHTFIELD:
                return true;
            default:
                return false;
        }
    }

    [[nodiscard]] auto ClassifyActor(const actor_info_t &inf) noexcept -> ColliderTag {
        switch (inf.type) {
            case PxGeometryType::eCAPSULE:
                if (inf.radius < 0.35f && inf.half_height < 1.2f) return ColliderTag::Character;
                if (inf.radius < 0.25f) return ColliderTag::Foliage;
                return ColliderTag::Unknown;

            case PxGeometryType::eTRIANGLEMESH: {
                if (inf.is_terrain) return ColliderTag::Terrain;
                if (inf.bounds.min.x == FLT_MAX) return ColliderTag::Unknown;
                const uVec3 ext = inf.bounds.max - inf.bounds.min;
                const float vol = ext.x * ext.y * ext.z;
                if (vol > 5000.f) return ColliderTag::Building;
                if (inf.is_static) return ColliderTag::Prop;
                return ColliderTag::Unknown;
            }

            case PxGeometryType::eHEIGHTFIELD:
                return ColliderTag::Terrain;

            case PxGeometryType::eBOX: {
                if (!inf.is_static) return ColliderTag::Vehicle;
                const float max_e = std::max({inf.half_extents.x, inf.half_extents.y, inf.half_extents.z});
                const float min_e = std::min({inf.half_extents.x, inf.half_extents.y, inf.half_extents.z});
                if (min_e < 0.15f) return ColliderTag::Foliage;
                if (max_e > 8.f) return ColliderTag::Building;
                return ColliderTag::Prop;
            }

            default:
                return ColliderTag::Unknown;
        }
    }

    auto GenerateBoxTriangles(const px_transform_t &transform, const uVec3 &he) noexcept -> std::vector<triangle_t> {
        std::array<uVec3, 8> corners;
        int idx = 0;
        for (int x: {-1, 1})
            for (int y: {-1, 1})
                for (int z: {-1, 1})
                    corners[idx++] = transform.TransformPoint({x * he.x, y * he.y, z * he.z});

        constexpr std::array<std::array < int, 3>
        ,
        12 > faces{
            {
                {0, 1, 2}, {1, 3, 2}, {4, 6, 5}, {5, 6, 7},
                {0, 2, 4}, {2, 6, 4}, {1, 5, 3}, {3, 5, 7},
                {0, 4, 1}, {1, 4, 5}, {2, 3, 6}, {3, 7, 6}
            }
        };

        std::vector<triangle_t> tris;
        tris.reserve(12);
        for (const auto &f: faces) {
            const auto &v0 = corners[f[0]], &v1 = corners[f[1]], &v2 = corners[f[2]];
            if ((v1 - v0).Cross(v2 - v0).LengthSqr() < 1e-6f) continue;
            tris.push_back({v0, v1, v2});
        }
        return tris;
    }

    auto GenerateMeshTriangles(const px_transform_t &transform,
                               const px_triangle_mesh_geometry_t &geom) -> std::vector<triangle_t> {
        std::vector<triangle_t> out;
        if (!geom.mesh_ptr) return out;

        const auto mesh = drv->Read<triangle_mesh_t>(geom.mesh_ptr);
        if (!mesh.nb_vertices || !mesh.nb_triangles || !mesh.vertices || !mesh.triangles
            || mesh.nb_vertices > 500000 || mesh.nb_triangles > 500000)
            return out;

        const auto verts = drv->ReadVec<uVec3>(reinterpret_cast<uintptr_t>(mesh.vertices), mesh.nb_vertices);
        if (verts.size() != mesh.nb_vertices) return out;

        bool has16 = false;
        {
            const uintptr_t tri_ptr = reinterpret_cast<uintptr_t>(mesh.triangles);
            const auto t16 = drv->ReadVec<uint16_t>(tri_ptr, 3);
            const auto t32 = drv->ReadVec<uint32_t>(tri_ptr, 3);
            const bool v16 = t16.size() == 3 && t16[0] < mesh.nb_vertices && t16[1] < mesh.nb_vertices && t16[2] < mesh.
                             nb_vertices;
            const bool v32 = t32.size() == 3 && t32[0] < mesh.nb_vertices && t32[1] < mesh.nb_vertices && t32[2] < mesh.
                             nb_vertices;
            if (v16 && !v32) has16 = true;
            else if (v32 && !v16) has16 = false;
            else if (v16 && v32) has16 = (mesh.nb_vertices <= 65535);
            else return out;
        }

        const uintptr_t tri_ptr = reinterpret_cast<uintptr_t>(mesh.triangles);
        std::vector<uint32_t> indices;

        if (has16) {
            auto s = drv->ReadVec<uint16_t>(tri_ptr, mesh.nb_triangles * 3);
            if (s.size() != mesh.nb_triangles * 3) return out;
            indices.reserve(s.size());
            for (auto i: s) indices.push_back(static_cast<uint32_t>(i));
        } else {
            indices = drv->ReadVec<uint32_t>(tri_ptr, mesh.nb_triangles * 3);
            if (indices.size() != mesh.nb_triangles * 3) return out;
        }

        const auto scale_mat = geom.scale.ToMat33();
        out.reserve(mesh.nb_triangles);

        for (std::size_t i = 0; i + 2 < indices.size(); i += 3) {
            const auto i0 = indices[i], i1 = indices[i + 1], i2 = indices[i + 2];
            if (i0 >= verts.size() || i1 >= verts.size() || i2 >= verts.size()) continue;
            const auto w0 = transform.TransformPoint(scale_mat.Transform(verts[i0]));
            const auto w1 = transform.TransformPoint(scale_mat.Transform(verts[i1]));
            const auto w2 = transform.TransformPoint(scale_mat.Transform(verts[i2]));
            if ((w1 - w0).Cross(w2 - w0).LengthSqr() < 1e-6f) continue;
            out.push_back({w0, w1, w2});
        }
        return out;
    }

    auto GenerateHeightfieldTriangles(const px_transform_t &transform,
                                      const px_heightfield_geometry_t &geom,
                                      int downsample = 8) -> std::vector<triangle_t> {
        std::vector<triangle_t> out;
        if (!geom.hf_data_ptr) return out;

        const auto hfd = drv->Read<heightfield_data_t>(geom.hf_data_ptr);
        if (!hfd.nb_rows || !hfd.nb_columns || !hfd.samples_ptr) return out;
        if (hfd.nb_rows > 4096 || hfd.nb_columns > 4096) return out;

        const uint32_t rows = hfd.nb_rows;
        const uint32_t cols = hfd.nb_columns;
        const uint32_t total = rows * cols;

        const auto samples = drv->ReadVec<heightfield_sample_t>(hfd.samples_ptr, total);
        if (samples.size() != total) return out;

        const int step = std::max(1, downsample);

        auto GetWorldPos = [&](uint32_t r, uint32_t c) -> uVec3 {
            const auto &s = samples[r * cols + c];
            const uVec3 local = {
                static_cast<float>(c) * geom.column_scale,
                static_cast<float>(s.height) * geom.height_scale,
                static_cast<float>(r) * geom.row_scale
            };
            return transform.TransformPoint(local);
        };

        for (uint32_t r = 0; r + step < rows; r += step) {
            for (uint32_t c = 0; c + step < cols; c += step) {
                const uVec3 v00 = GetWorldPos(r, c);
                const uVec3 v10 = GetWorldPos(r + step, c);
                const uVec3 v01 = GetWorldPos(r, c + step);
                const uVec3 v11 = GetWorldPos(r + step, c + step);

                if ((v10 - v00).Cross(v01 - v00).LengthSqr() > 1e-6f)
                    out.push_back({v00, v10, v01});
                if ((v01 - v11).Cross(v10 - v11).LengthSqr() > 1e-6f)
                    out.push_back({v11, v01, v10});
            }
        }
        return out;
    }

    auto ReadMeshHalfExtents(uintptr_t mesh_ptr,
                             const px_transform_t &world_transform) noexcept -> uVec3 {
        if (!mesh_ptr) return {1.f, 1.f, 1.f};
        const uVec3 e = drv->Read<uVec3>(mesh_ptr + 0x44);
        auto ok = [](float f) { return std::isfinite(f) && std::abs(f) < 10000.f; };
        if (!ok(e.x) || !ok(e.y) || !ok(e.z)) return {1.f, 1.f, 1.f};
        const uVec3 ax = world_transform.rotation.rotate({e.x, 0, 0});
        const uVec3 ay = world_transform.rotation.rotate({0, e.y, 0});
        const uVec3 az = world_transform.rotation.rotate({0, 0, e.z});
        return {
            std::abs(ax.x) + std::abs(ay.x) + std::abs(az.x),
            std::abs(ax.y) + std::abs(ay.y) + std::abs(az.y),
            std::abs(ax.z) + std::abs(ay.z) + std::abs(az.z)
        };
    }

    auto ComputeAabb(const std::vector<triangle_t> &tris) noexcept -> aabb_t {
        aabb_t b;
        for (const auto &t: tris) {
            b.Expand(t.v0);
            b.Expand(t.v1);
            b.Expand(t.v2);
        }
        return b;
    }

    auto ComputeAabbFromIndices(const std::vector<triangle_t> &tris,
                                const std::vector<std::size_t> &idx) noexcept -> aabb_t {
        aabb_t b;
        for (auto i: idx) {
            b.Expand(tris[i].v0);
            b.Expand(tris[i].v1);
            b.Expand(tris[i].v2);
        }
        return b;
    }

    auto BuildBvh(const std::vector<triangle_t> &tris, std::vector<std::size_t> &indices,
                  int depth = 0) -> bvh_node_t * {
        auto *node = new bvh_node_t();
        node->bounds = ComputeAabbFromIndices(tris, indices);
        if (indices.size() <= 16 || depth > 12) {
            node->triangle_indices = indices;
            return node;
        }
        const int axis = node->bounds.LongestAxis();
        auto mid = indices.begin() + indices.size() / 2;
        std::nth_element(indices.begin(), mid, indices.end(), [&](std::size_t a, std::size_t b) {
            const uVec3 ca = tris[a].Center(), cb = tris[b].Center();
            return (&ca.x)[axis] < (&cb.x)[axis];
        });
        std::vector<std::size_t> l(indices.begin(), mid), r(mid, indices.end());
#pragma omp parallel sections
        {
#pragma omp section
            node->left.reset(BuildBvh(tris, l, depth + 1));
#pragma omp section
            node->right.reset(BuildBvh(tris, r, depth + 1));
        }
        return node;
    }

    auto BuildActorBvh(actor_info_t &actor) -> void {
        if (actor.triangles.empty()) return;
        std::vector<std::size_t> indices(actor.triangles.size());
        std::iota(indices.begin(), indices.end(), 0);
        actor.bounds = ComputeAabb(actor.triangles);
        actor.bvh_root.reset(BuildBvh(actor.triangles, indices));
    }

    auto RayIntersectsTriangle(const uVec3 &o, const uVec3 &d, const triangle_t &tri,
                               float &out_t, uVec3 &out_n) noexcept -> bool {
        const uVec3 e1 = tri.v1 - tri.v0, e2 = tri.v2 - tri.v0, pv = d.Cross(e2);
        const float det = e1.Dot(pv);
        if (std::fabs(det) < 1e-6f) return false;
        const float inv = 1.f / det;
        const uVec3 tv = o - tri.v0;
        const float u = tv.Dot(pv) * inv;
        if (u < 0.f || u > 1.f) return false;
        const uVec3 qv = tv.Cross(e1);
        const float v = d.Dot(qv) * inv;
        if (v < 0.f || u + v > 1.f) return false;
        const float t = e2.Dot(qv) * inv;
        if (t <= 0.f) return false;
        out_t = t;
        out_n = e1.Cross(e2).Normalized();
        return true;
    }

    auto RaycastBvh(const bvh_node_t *node, const uVec3 &o, const uVec3 &d,
                    float &closest_t, physx_hit_t &best_hit,
                    const std::vector<triangle_t> &tris) -> bool {
        float tmin, tmax;
        if (!node->bounds.Intersects(o, d, tmin, tmax)) return false;
        bool hit = false;
        if (!node->left && !node->right) {
            for (std::size_t idx: node->triangle_indices) {
                float t;
                uVec3 n;
                if (RayIntersectsTriangle(o, d, tris[idx], t, n) && t < closest_t) {
                    closest_t = t;
                    best_hit.point = o + d * t;
                    best_hit.normal = n;
                    best_hit.distance = t;
                    best_hit.did_hit = true;
                    hit = true;
                }
            }
            return hit;
        }
        if (node->left) hit |= RaycastBvh(node->left.get(), o, d, closest_t, best_hit, tris);
        if (node->right) hit |= RaycastBvh(node->right.get(), o, d, closest_t, best_hit, tris);
        return hit;
    }

    auto RayIntersectsObb(const uVec3 &o, const uVec3 &d, const actor_info_t &a) noexcept -> float {
        const uVec3 lo = a.world_transform.InvTransform(o);
        const uVec3 ld = a.world_transform.InvTransformDir(d);
        float tmin = -FLT_MAX, tmax = FLT_MAX;
        const float os[3] = {lo.x, lo.y, lo.z}, ds[3] = {ld.x, ld.y, ld.z};
        const float hs[3] = {a.half_extents.x, a.half_extents.y, a.half_extents.z};
        for (int i = 0; i < 3; ++i) {
            if (ds[i] != 0.f) {
                float t1 = (-hs[i] - os[i]) / ds[i], t2 = (hs[i] - os[i]) / ds[i];
                if (t1 > t2) std::swap(t1, t2);
                tmin = std::max(tmin, t1);
                tmax = std::min(tmax, t2);
                if (tmin > tmax) return -1.f;
            } else if (std::abs(os[i]) > hs[i]) return -1.f;
        }
        return tmax > 0.f ? (tmin > 0.f ? tmin : tmax) : -1.f;
    }

    auto RayIntersectsSphere(const uVec3 &o, const uVec3 &d, const actor_info_t &a) noexcept -> float {
        const uVec3 oc = o - a.world_transform.position;
        const float A = d.Dot(d), B = 2.f * oc.Dot(d), C = oc.Dot(oc) - a.radius * a.radius;
        const float disc = B * B - 4.f * A * C;
        if (disc < 0.f) return -1.f;
        const float sq = std::sqrt(disc);
        float t1 = (-B - sq) / (2.f * A), t2 = (-B + sq) / (2.f * A);
        if (t1 > t2) std::swap(t1, t2);
        return t1 > 0.f ? t1 : (t2 > 0.f ? t2 : -1.f);
    }

    auto RayIntersectsCapsule(const uVec3 &o, const uVec3 &d, const actor_info_t &a) noexcept -> float {
        const uVec3 lo = a.world_transform.InvTransform(o);
        const uVec3 ld = a.world_transform.InvTransformDir(d);
        const float r = a.radius, hh = a.half_height;

        auto HitSphere = [&](float cx) -> float {
            const uVec3 oc = lo - uVec3{cx, 0, 0};
            const float A = ld.Dot(ld), B = 2.f * oc.Dot(ld), C = oc.Dot(oc) - r * r;
            const float disc = B * B - 4.f * A * C;
            if (disc < 0.f) return -1.f;
            const float sq = std::sqrt(disc);
            float t1 = (-B - sq) / (2.f * A), t2 = (-B + sq) / (2.f * A);
            if (t1 > t2) std::swap(t1, t2);
            return t1 > 0.f ? t1 : (t2 > 0.f ? t2 : -1.f);
        };

        float best = FLT_MAX;
        const float A = ld.y * ld.y + ld.z * ld.z, B = 2.f * (lo.y * ld.y + lo.z * ld.z), C =
                lo.y * lo.y + lo.z * lo.z - r * r;
        if (std::abs(A) > 1e-6f) {
            const float disc = B * B - 4.f * A * C;
            if (disc >= 0.f) {
                const float sq = std::sqrt(disc);
                float t1 = (-B - sq) / (2.f * A), t2 = (-B + sq) / (2.f * A);
                if (t1 > t2) std::swap(t1, t2);
                for (float t: {t1, t2})
                    if (t > 0.f) {
                        const float px = lo.x + t * ld.x;
                        if (px >= -hh && px <= hh) best = std::min(best, t);
                    }
            }
        }
        const float ts1 = HitSphere(-hh), ts2 = HitSphere(hh);
        if (ts1 > 0.f) best = std::min(best, ts1);
        if (ts2 > 0.f) best = std::min(best, ts2);
        return best < FLT_MAX ? best : -1.f;
    }

    auto CalcBoxNormal(const uVec3 &pt, const actor_info_t &a) noexcept -> uVec3 {
        const uVec3 lp = a.world_transform.InvTransform(pt), e = a.half_extents;
        uVec3 n{};
        if (std::abs(lp.x - e.x) < 0.001f) n = {1, 0, 0};
        else if (std::abs(lp.x + e.x) < 0.001f) n = {-1, 0, 0};
        else if (std::abs(lp.y - e.y) < 0.001f) n = {0, 1, 0};
        else if (std::abs(lp.y + e.y) < 0.001f) n = {0, -1, 0};
        else if (std::abs(lp.z - e.z) < 0.001f) n = {0, 0, 1};
        else if (std::abs(lp.z + e.z) < 0.001f) n = {0, 0, -1};
        return a.world_transform.Rotate(n);
    }

    auto CalcCapsuleNormal(const uVec3 &pt, const actor_info_t &a) noexcept -> uVec3 {
        const uVec3 lp = a.world_transform.InvTransform(pt);
        const uVec3 axis = {std::max(-a.half_height, std::min(a.half_height, lp.x)), 0, 0};
        return a.world_transform.Rotate((lp - axis).Normalized());
    }

    auto ProcessShape(actor_info_t &inf, const np_shape_t &shape, const px_transform_t &) -> void {
        const bool ext_geom = (shape.shape.control_state & 1) != 0 && shape.shape.stream_ptr != 0;

        auto TryReadGeom = [&](uintptr_t addr) -> std::pair<geometry_union_t, bool> {
            if (!addr) return {{}, false};
            auto g = drv->Read<geometry_union_t>(addr);
            const auto t = g.GetType();
            if (t == PxGeometryType::eINVALID) return {{}, false};
            switch (t) {
                case PxGeometryType::eBOX: {
                    const auto &b = reinterpret_cast<const px_box_geometry_t &>(g.geom);
                    if (!b.Valid() || (b.half_extents.x < 0.01f && b.half_extents.y < 0.01f && b.half_extents.z <
                                       0.01f))
                        return {{}, false};
                    break;
                }
                case PxGeometryType::eSPHERE: {
                    const auto &s = reinterpret_cast<const px_sphere_geometry_t &>(g.geom);
                    if (!s.Valid()) return {{}, false};
                    break;
                }
                case PxGeometryType::eCAPSULE: {
                    const auto &c = reinterpret_cast<const px_capsule_geometry_t &>(g.geom);
                    if (!c.Valid()) return {{}, false};
                    break;
                }
                case PxGeometryType::eTRIANGLEMESH:
                case PxGeometryType::eCONVEXMESH: {
                    const auto &m = reinterpret_cast<const px_triangle_mesh_geometry_t &>(g.geom);
                    if (!m.mesh_ptr) return {{}, false};
                    break;
                }
                case PxGeometryType::eHEIGHTFIELD: {
                    const auto &h = reinterpret_cast<const px_heightfield_geometry_t &>(g.geom);
                    if (!h.hf_data_ptr) return {{}, false};
                    break;
                }
                default: break;
            }
            return {g, true};
        };

        geometry_union_t geom{};
        bool ok = false;

        if (ext_geom) {
            auto [g, valid] = TryReadGeom(shape.shape.stream_ptr + 0x40);
            if (valid) {
                geom = g;
                ok = true;
            }
        }
        if (!ok) {
            geom = shape.shape.shape_core.core.geometry;
            ok = (geom.GetType() != PxGeometryType::eINVALID);
        }
        if (!ok) return;

        inf.type = geom.GetType();
        const auto &gb = geom.geom;

        switch (inf.type) {
            case PxGeometryType::eBOX: {
                const auto &g = reinterpret_cast<const px_box_geometry_t &>(gb);
                if (!g.Valid()) return;
                inf.half_extents = g.half_extents;
                inf.triangles = GenerateBoxTriangles(inf.world_transform, g.half_extents);
                break;
            }
            case PxGeometryType::eSPHERE: {
                const auto &g = reinterpret_cast<const px_sphere_geometry_t &>(gb);
                if (!g.Valid()) return;
                inf.radius = g.radius;
                break;
            }
            case PxGeometryType::eCAPSULE: {
                const auto &g = reinterpret_cast<const px_capsule_geometry_t &>(gb);
                if (!g.Valid()) return;
                inf.radius = g.radius;
                inf.half_height = g.half_height;
                break;
            }
            case PxGeometryType::eTRIANGLEMESH: {
                const auto &g = reinterpret_cast<const px_triangle_mesh_geometry_t &>(gb);
                inf.half_extents = ReadMeshHalfExtents(g.mesh_ptr, inf.world_transform);
                inf.triangles = GenerateMeshTriangles(inf.world_transform, g);
                break;
            }
            case PxGeometryType::eCONVEXMESH: {
                const auto &g = reinterpret_cast<const px_triangle_mesh_geometry_t &>(gb);
                if (!g.mesh_ptr) return;
                inf.half_extents = ReadMeshHalfExtents(g.mesh_ptr, inf.world_transform);
                if (inf.half_extents.x < 0.01f && inf.half_extents.y < 0.01f && inf.half_extents.z < 0.01f) return;
                inf.triangles = GenerateBoxTriangles(inf.world_transform, inf.half_extents);
                inf.type = PxGeometryType::eBOX;
                break;
            }
            case PxGeometryType::eHEIGHTFIELD: {
                const auto &g = reinterpret_cast<const px_heightfield_geometry_t &>(gb);
                if (!g.hf_data_ptr) return;
                inf.is_terrain = true;
                inf.half_extents = {g.column_scale * 512.f, 100.f, g.row_scale * 512.f};
                inf.triangles = GenerateHeightfieldTriangles(inf.world_transform, g, 8);
                inf.type = PxGeometryType::eTRIANGLEMESH;
                break;
            }
            default: return;
        }
    }

    [[nodiscard]] auto GetPhysicsInstance() noexcept -> uintptr_t {
        return drv->Read<uintptr_t>(global::unity_player + offsets::unity::np_physx);
    }

    auto CacheActors(bool force_statics = false) -> void {
        auto new_dynamics = std::make_shared<std::vector<actor_info_t> >();
        auto new_statics = std::make_shared<std::vector<actor_info_t> >();

        const auto sdk_ptr = GetPhysicsInstance();
        if (!sdk_ptr) return;

        const auto scene_data = drv->Read<uintptr_t>(sdk_ptr + 0x08);
        const auto scene_count = drv->Read<uint32_t>(sdk_ptr + 0x10);
        if (!scene_data || !scene_count || scene_count > 64) return;

        const auto scene_ptrs = drv->ReadVec<uintptr_t>(scene_data, scene_count);

        for (const auto &scene_ptr: scene_ptrs) {
            if (!scene_ptr) continue;

            const auto actor_data = drv->Read<uintptr_t>(scene_ptr + 0x23C8);
            const auto actor_count = drv->Read<uint32_t>(scene_ptr + 0x23D0);
            if (!actor_data || !actor_count || actor_count > 100000) continue;

            const auto actor_ptrs = drv->ReadVec<uintptr_t>(actor_data, actor_count);

            for (const auto &actor_ptr: actor_ptrs) {
                if (!actor_ptr) continue;

                const auto actor_base = drv->Read<px_actor_t>(actor_ptr);
                const bool is_dynamic = actor_base.type == PxConcreteType::eRIGID_DYNAMIC;
                const bool is_static = actor_base.type == PxConcreteType::eRIGID_STATIC;
                if (!is_dynamic && !is_static) continue;
                if (is_static && g_statics_built && !force_statics) continue;

                const auto rigid_actor = drv->Read<px_rigid_actor_t>(actor_ptr);
                const uint32_t sh_count = rigid_actor.shape_manager.shapes.GetCount();
                if (!sh_count) continue;

                px_transform_t actor_transform{};
                if (is_dynamic) {
                    const uintptr_t body_base = actor_ptr + 0x60;
                    const uint32_t ctrl = drv->Read<uint32_t>(body_base + 0x08);
                    const uint32_t buf_flags = drv->Read<uint32_t>(body_base + 0x11C);
                    const uintptr_t stream_ptr = drv->Read<uintptr_t>(body_base + 0x10);

                    if ((ctrl & 0x0F000000) == 0x05000000) {
                        actor_transform = (ctrl & 0x40)
                                              ? drv->Read<px_transform_t>(stream_ptr + 0xB0)
                                              : drv->Read<px_transform_t>(body_base + 0x30);
                    } else {
                        actor_transform = (buf_flags & 0x400)
                                              ? drv->Read<px_transform_t>(stream_ptr + 0xE0)
                                              : drv->Read<px_transform_t>(body_base + 0x50);

                        const auto b2a = drv->Read<px_transform_t>(body_base + 0xE0);
                        const float mag = b2a.rotation.x * b2a.rotation.x + b2a.rotation.y * b2a.rotation.y
                                          + b2a.rotation.z * b2a.rotation.z + b2a.rotation.w * b2a.rotation.w;
                        if (mag > 0.98f && mag < 1.02f &&
                            (b2a.position.x != 0.f || b2a.position.y != 0.f || b2a.position.z != 0.f))
                            actor_transform = actor_transform * b2a.Inversed();
                    }
                } else {
                    actor_transform = drv->Read<np_rigid_static_t>(actor_ptr).GetGlobalPose();
                }

                auto ValidF = [](float f) { return std::isfinite(f) && std::abs(f) < 150000.f; };
                auto ValidQ = [](float f) { return std::isfinite(f) && std::abs(f) <= 1.01f; };

                if (!ValidQ(actor_transform.rotation.x) || !ValidQ(actor_transform.rotation.y)
                    || !ValidQ(actor_transform.rotation.z) || !ValidQ(actor_transform.rotation.w)
                    || !ValidF(actor_transform.position.x) || !ValidF(actor_transform.position.y)
                    || !ValidF(actor_transform.position.z))
                    continue;

                std::vector<uintptr_t> shape_ptrs;
                if (sh_count == 1) {
                    shape_ptrs.push_back(reinterpret_cast<uintptr_t>(rigid_actor.shape_manager.shapes.single));
                } else {
                    const auto raw = drv->ReadVec<uintptr_t>(
                        reinterpret_cast<uintptr_t>(rigid_actor.shape_manager.shapes.list), sh_count);
                    shape_ptrs.insert(shape_ptrs.end(), raw.begin(), raw.end());
                }

                for (const auto &shape_ptr: shape_ptrs) {
                    if (!shape_ptr) continue;
                    const auto shape = drv->Read<np_shape_t>(shape_ptr);
                    if (!shape.shape.scene) continue;

                    actor_info_t inf{};
                    inf.is_static = is_static;
                    inf.actor_transform = actor_transform;
                    inf.world_transform = actor_transform * shape.GetLocalPose();

                    if (!ValidQ(inf.world_transform.rotation.x) || !ValidF(inf.world_transform.position.x)) continue;

                    ProcessShape(inf, shape, actor_transform);
                    if (inf.type == PxGeometryType::eINVALID) continue;

                    BuildActorBvh(inf);

                    inf.tag = ClassifyActor(inf);

                    if (inf.tag == ColliderTag::Foliage)
                        inf.blocks_visibility = false;

                    if (inf.type == PxGeometryType::eCAPSULE) {
                        if ((inf.radius < 0.3f && inf.half_height > 1.5f) || inf.radius < 0.15f)
                            inf.blocks_visibility = false;
                    }

                    if (inf.type == PxGeometryType::eBOX) {
                        const float min_he = std::min({inf.half_extents.x, inf.half_extents.y, inf.half_extents.z});
                        const float max_he = std::max({inf.half_extents.x, inf.half_extents.y, inf.half_extents.z});
                        if (min_he < 0.15f && max_he > 1.f) inf.blocks_visibility = false;
                    }

                    if (is_static) new_statics->push_back(std::move(inf));
                    else new_dynamics->push_back(std::move(inf));
                }
            }
        }

        std::lock_guard lock(g_actors_mutex);
        g_dynamic_actors = new_dynamics;
        if (!g_statics_built || force_statics) {
            if (!new_statics->empty()) {
                g_static_actors = new_statics;
                g_statics_built = true;
            }
        }
    }

    [[nodiscard]] auto Raycast(const uVec3 &origin, const uVec3 &direction,
                               float max_dist = FLT_MAX, bool statics_only = false) -> physx_hit_t {
        physx_hit_t result{};
        std::lock_guard lock(g_actors_mutex);
        float closest = max_dist;

        auto Cast = [&](const std::shared_ptr<std::vector<actor_info_t> > &list) {
            if (!list) return;
            for (const auto &actor: *list) {
                if (actor.type == PxGeometryType::eINVALID) continue;
                switch (actor.type) {
                    case PxGeometryType::eBOX: {
                        const float t = RayIntersectsObb(origin, direction, actor);
                        if (t >= 0.f && t < closest) {
                            closest = t;
                            result.did_hit = true;
                            result.collider = static_cast<const collider_info_t &>(actor);
                            result.distance = t;
                            result.point = origin + direction * t;
                            result.normal = CalcBoxNormal(result.point, actor);
                        }
                        break;
                    }
                    case PxGeometryType::eSPHERE: {
                        const float t = RayIntersectsSphere(origin, direction, actor);
                        if (t >= 0.f && t < closest) {
                            closest = t;
                            result.did_hit = true;
                            result.collider = static_cast<const collider_info_t &>(actor);
                            result.distance = t;
                            result.point = origin + direction * t;
                            result.normal = (result.point - actor.world_transform.position).Normalized();
                        }
                        break;
                    }
                    case PxGeometryType::eCAPSULE: {
                        const float t = RayIntersectsCapsule(origin, direction, actor);
                        if (t >= 0.f && t < closest) {
                            closest = t;
                            result.did_hit = true;
                            result.collider = static_cast<const collider_info_t &>(actor);
                            result.distance = t;
                            result.point = origin + direction * t;
                            result.normal = CalcCapsuleNormal(result.point, actor);
                        }
                        break;
                    }
                    case PxGeometryType::eTRIANGLEMESH: {
                        if (!actor.bvh_root) break;
                        float tmin, tmax;
                        if (!actor.bounds.Intersects(origin, direction, tmin, tmax)) break;
                        physx_hit_t mesh_hit{};
                        if (RaycastBvh(actor.bvh_root.get(), origin, direction, closest, mesh_hit, actor.triangles)) {
                            result = mesh_hit;
                            result.collider = static_cast<const collider_info_t &>(actor);
                        }
                        break;
                    }
                    default: break;
                }
            }
        };

        Cast(g_static_actors);
        if (!statics_only) Cast(g_dynamic_actors);
        return result;
    }

    [[nodiscard]] auto Linecast(const uVec3 &from, const uVec3 &to) -> physx_hit_t {
        const uVec3 delta = to - from;
        return Raycast(from, delta.Normalized(), delta.Length());
    }

    [[nodiscard]] auto IsVisible(const uVec3 &from, const uVec3 &to) -> bool {
        std::shared_ptr<std::vector<actor_info_t> > s_ptr, d_ptr;
        {
            std::lock_guard lock(g_actors_mutex);
            s_ptr = g_static_actors;
            d_ptr = g_dynamic_actors;
        }

        if ((!s_ptr || s_ptr->empty()) && (!d_ptr || d_ptr->empty())) return true;

        constexpr std::array<std::pair<float, float>, 4> HEIGHT_PAIRS{
            {
                {1.6f, 1.4f},
                {1.6f, 0.8f},
                {1.0f, 1.4f},
                {0.1f, 0.1f},
            }
        };

        auto TestList = [&](const std::shared_ptr<std::vector<actor_info_t> > &list,
                            const uVec3 &origin, const uVec3 &dir, float adj_dist) -> bool {
            if (!list) return false;
            for (const auto &actor: *list) {
                if (actor.type == PxGeometryType::eINVALID) continue;
                if (!IsSolidCollider(actor)) continue;
                if (!actor.blocks_visibility) continue;

                float t = -1.f;
                switch (actor.type) {
                    case PxGeometryType::eBOX: t = RayIntersectsObb(origin, dir, actor);
                        break;
                    case PxGeometryType::eSPHERE: t = RayIntersectsSphere(origin, dir, actor);
                        break;
                    case PxGeometryType::eCAPSULE: t = RayIntersectsCapsule(origin, dir, actor);
                        break;
                    case PxGeometryType::eTRIANGLEMESH: {
                        if (!actor.bvh_root) break;
                        float tmin, tmax;
                        if (!actor.bounds.Intersects(origin, dir, tmin, tmax) || tmin > adj_dist) break;
                        physx_hit_t mh{};
                        float tmp = adj_dist;
                        if (RaycastBvh(actor.bvh_root.get(), origin, dir, tmp, mh, actor.triangles))
                            t = mh.distance;
                        break;
                    }
                    default: break;
                }
                if (t >= 0.f && t < adj_dist) return true;
            }
            return false;
        };

        for (const auto &[from_h, to_h]: HEIGHT_PAIRS) {
            const uVec3 eye = from + uVec3{0, from_h, 0};
            const uVec3 target = to + uVec3{0, to_h, 0};

            const uVec3 delta = target - eye;
            const float dist = delta.Length();
            if (dist < 0.001f) return true;

            const uVec3 dir = delta * (1.f / dist);
            constexpr float BIAS = 0.25f;
            const float adj_dist = dist - BIAS * 2.f;
            if (adj_dist <= 0.f) return true;

            const uVec3 origin = eye + dir * BIAS;

            if (!TestList(s_ptr, origin, dir, adj_dist) && !TestList(d_ptr, origin, dir, adj_dist))
                return true;
        }

        return false;
    }

    auto SnapshotActors() -> std::pair<
        std::shared_ptr<std::vector<actor_info_t> >,
        std::shared_ptr<std::vector<actor_info_t> > > {
        std::lock_guard lock(g_actors_mutex);
        return {g_static_actors, g_dynamic_actors};
    }

    [[nodiscard]] auto IsVisibleFromSnapshot(
        const uVec3 &from, const uVec3 &to,
        const std::shared_ptr<std::vector<actor_info_t> > &s_ptr,
        const std::shared_ptr<std::vector<actor_info_t> > &d_ptr) -> bool {
        if ((!s_ptr || s_ptr->empty()) && (!d_ptr || d_ptr->empty())) return true;

        constexpr std::array<std::pair<float, float>, 4> HEIGHT_PAIRS{
            {
                {1.6f, 1.4f},
                {1.6f, 0.8f},
                {1.0f, 1.4f},
                {0.1f, 0.1f},
            }
        };

        auto TestList = [&](const std::shared_ptr<std::vector<actor_info_t> > &list,
                            const uVec3 &origin, const uVec3 &dir, float adj_dist) -> bool {
            if (!list) return false;
            for (const auto &actor: *list) {
                if (actor.type == PxGeometryType::eINVALID) continue;
                if (!IsSolidCollider(actor)) continue;
                if (!actor.blocks_visibility) continue;

                float t = -1.f;
                switch (actor.type) {
                    case PxGeometryType::eBOX: t = RayIntersectsObb(origin, dir, actor);
                        break;
                    case PxGeometryType::eSPHERE: t = RayIntersectsSphere(origin, dir, actor);
                        break;
                    case PxGeometryType::eCAPSULE: t = RayIntersectsCapsule(origin, dir, actor);
                        break;
                    case PxGeometryType::eTRIANGLEMESH: {
                        if (!actor.bvh_root) break;
                        float tmin, tmax;
                        if (!actor.bounds.Intersects(origin, dir, tmin, tmax) || tmin > adj_dist) break;
                        physx_hit_t mh{};
                        float tmp = adj_dist;
                        if (RaycastBvh(actor.bvh_root.get(), origin, dir, tmp, mh, actor.triangles))
                            t = mh.distance;
                        break;
                    }
                    default: break;
                }
                if (t >= 0.f && t < adj_dist) return true;
            }
            return false;
        };

        for (const auto &[from_h, to_h]: HEIGHT_PAIRS) {
            const uVec3 eye = from + uVec3{0, from_h, 0};
            const uVec3 target = to + uVec3{0, to_h, 0};

            const uVec3 delta = target - eye;
            const float dist = delta.Length();
            if (dist < 0.001f) return true;

            const uVec3 dir = delta * (1.f / dist);
            constexpr float BIAS = 0.25f;
            const float adj_dist = dist - BIAS * 2.f;
            if (adj_dist <= 0.f) return true;

            const uVec3 origin = eye + dir * BIAS;

            if (!TestList(s_ptr, origin, dir, adj_dist) && !TestList(d_ptr, origin, dir, adj_dist))
                return true;
        }

        return false;
    }

    [[nodiscard]] auto FindSniperLanes(
        const uVec3 &origin,
        float cone_half_angle_deg = 60.f,
        float min_clear_dist = 150.f,
        float max_dist = 600.f,
        int ray_count = 64
    ) -> std::vector<sniper_lane_t> {
        std::shared_ptr<std::vector<actor_info_t> > s_ptr, d_ptr;
        {
            std::lock_guard lock(g_actors_mutex);
            s_ptr = g_static_actors;
            d_ptr = g_dynamic_actors;
        }

        std::vector<sniper_lane_t> lanes;
        const float cone_cos = std::cos(cone_half_angle_deg * 3.14159265f / 180.f);
        constexpr float GOLDEN = 2.39996323f;

        const uVec3 forward = uVec3{camera.matrix._13, camera.matrix._23, camera.matrix._33}.Normalized();

        uVec3 right = uVec3{0, 1, 0}.Cross(forward).Normalized();
        if (right.LengthSqr() < 0.01f)
            right = uVec3{1, 0, 0}.Cross(forward).Normalized();
        const uVec3 up = forward.Cross(right).Normalized();

        auto CheckAll = [&](const uVec3 &dir, float &clear) {
            auto CheckOne = [&](const std::shared_ptr<std::vector<actor_info_t> > &list) {
                if (!list) return;
                for (const auto &actor: *list) {
                    if (actor.type == PxGeometryType::eINVALID) continue;
                    if (!IsSolidCollider(actor)) continue;

                    float t = -1.f;
                    switch (actor.type) {
                        case PxGeometryType::eBOX: t = RayIntersectsObb(origin, dir, actor);
                            break;
                        case PxGeometryType::eSPHERE: t = RayIntersectsSphere(origin, dir, actor);
                            break;
                        case PxGeometryType::eCAPSULE: t = RayIntersectsCapsule(origin, dir, actor);
                            break;
                        case PxGeometryType::eTRIANGLEMESH: {
                            if (!actor.bvh_root) break;
                            float tmin, tmax;
                            if (!actor.bounds.Intersects(origin, dir, tmin, tmax) || tmin > clear) break;
                            physx_hit_t mh{};
                            float tmp = clear;
                            if (RaycastBvh(actor.bvh_root.get(), origin, dir, tmp, mh, actor.triangles))
                                t = mh.distance;
                            break;
                        }
                        default: break;
                    }
                    if (t > 0.f && t < clear) clear = t;
                }
            };
            CheckOne(s_ptr);
            CheckOne(d_ptr);
        };

        for (int i = 0; i < ray_count; ++i) {
            const float fi = static_cast<float>(i);
            const float fn = static_cast<float>(ray_count);
            const float phi = fi * GOLDEN;
            const float theta = std::acos(1.f - (fi / fn) * (1.f - cone_cos));
            const float st = std::sin(theta);

            const uVec3 dir = (forward * std::cos(theta)
                               + right * (st * std::cos(phi))
                               + up * (st * std::sin(phi))).Normalized();

            float clear = max_dist;
            CheckAll(dir, clear);

            if (clear >= min_clear_dist)
                lanes.push_back({dir, clear, origin + dir * clear});
        }

        std::sort(lanes.begin(), lanes.end(), [](const sniper_lane_t &a, const sniper_lane_t &b) {
            return a.clear_distance > b.clear_distance;
        });

        return lanes;
    }

    auto DrawDebug(ImDrawList *draw, const uVec3 &local_pos) -> void {
        std::lock_guard lock(g_actors_mutex);
        if (!g_static_actors && !g_dynamic_actors) return;

        const float sw = global::screen_size.x;
        const float sh = global::screen_size.y;
        constexpr float MAX_EXTENT = 500.f;
        constexpr float DRAW_DIST_MESH = 400.f;
        constexpr float DRAW_DIST_OTHER = 120.f;

        auto Project = [&](const uVec3 &world, uVec2 &out) -> bool {
            uVec2 cs{};
            if (!WorldToScreen(world, cs)) return false;
            if (!std::isfinite(cs.x) || !std::isfinite(cs.y)) return false;
            out = cs;
            return true;
        };

        static constexpr int kSigns[8][3] = {
            {-1, -1, -1}, {1, -1, -1}, {-1, 1, -1}, {1, 1, -1},
            {-1, -1, 1}, {1, -1, 1}, {-1, 1, 1}, {1, 1, 1}
        };
        static constexpr int kEdges[12][2] = {
            {0, 1}, {1, 3}, {3, 2}, {2, 0},
            {4, 5}, {5, 7}, {7, 6}, {6, 4},
            {0, 4}, {1, 5}, {2, 6}, {3, 7}
        };

        auto DrawWireBox = [&](const uVec3 corners[8], ImColor color, float thickness) {
            uVec2 c2d[8];
            bool vis[8];
            int n = 0;
            for (int i = 0; i < 8; ++i) {
                vis[i] = Project(corners[i], c2d[i]);
                if (vis[i]) ++n;
            }
            if (!n) return;
            for (const auto &e: kEdges) {
                if (!vis[e[0]] || !vis[e[1]]) continue;
                const uVec2 &a = c2d[e[0]], &b = c2d[e[1]];
                if (std::abs(a.x - b.x) > sw * 2.f || std::abs(a.y - b.y) > sh * 2.f) continue;
                draw->AddLine(ImVec2(a.x, a.y), ImVec2(b.x, b.y), color, thickness);
            }
        };

        auto DrawList = [&](const std::shared_ptr<std::vector<actor_info_t> > &list, bool is_static) {
            if (!list) return;
            const float line_w = is_static ? 1.f : 1.5f;
            const int alpha_box = is_static ? 100 : 180;
            const int alpha_mesh = is_static ? 80 : 160;

            for (const auto &actor: *list) {
                if (actor.type == PxGeometryType::eINVALID) continue;

                ImColor color;
                switch (actor.tag) {
                    case ColliderTag::Building: color = ImColor(255, 255, 0, alpha_mesh);
                        break;
                    case ColliderTag::Prop: color = ImColor(0, 200, 255, alpha_box);
                        break;
                    case ColliderTag::Vehicle: color = ImColor(255, 140, 0, alpha_box);
                        break;
                    case ColliderTag::Character: color = ImColor(0, 255, 0, alpha_box);
                        break;
                    case ColliderTag::Foliage: color = ImColor(30, 120, 30, alpha_box);
                        break;
                    case ColliderTag::Terrain: color = ImColor(120, 80, 30, alpha_mesh);
                        break;
                    default:
                        switch (actor.type) {
                            case PxGeometryType::eBOX: color = ImColor(0, 255, 255, alpha_box);
                                break;
                            case PxGeometryType::eSPHERE: color = ImColor(255, 165, 0, alpha_box);
                                break;
                            case PxGeometryType::eCAPSULE: color = ImColor(255, 0, 255, alpha_box);
                                break;
                            case PxGeometryType::eTRIANGLEMESH: color = ImColor(255, 255, 0, alpha_mesh);
                                break;
                            default: continue;
                        }
                }

                if (actor.type == PxGeometryType::eTRIANGLEMESH) {
                    if (actor.bounds.min.x == FLT_MAX) continue;
                    const uVec3 &bmin = actor.bounds.min, &bmax = actor.bounds.max;
                    const uVec3 ext = bmax - bmin;
                    if (ext.x <= 0.f || ext.y <= 0.f || ext.z <= 0.f) continue;
                    if (ext.x > MAX_EXTENT || ext.y > MAX_EXTENT || ext.z > MAX_EXTENT) continue;

                    const uVec3 closest{
                        std::max(bmin.x, std::min(local_pos.x, bmax.x)),
                        std::max(bmin.y, std::min(local_pos.y, bmax.y)),
                        std::max(bmin.z, std::min(local_pos.z, bmax.z))
                    };
                    if (local_pos.DistTo(closest) > DRAW_DIST_MESH) continue;

                    const uVec3 corners[8] = {
                        {bmin.x, bmin.y, bmin.z}, {bmax.x, bmin.y, bmin.z},
                        {bmin.x, bmax.y, bmin.z}, {bmax.x, bmax.y, bmin.z},
                        {bmin.x, bmin.y, bmax.z}, {bmax.x, bmin.y, bmax.z},
                        {bmin.x, bmax.y, bmax.z}, {bmax.x, bmax.y, bmax.z}
                    };
                    DrawWireBox(corners, color, line_w);
                    uVec2 cs{};
                    if (Project((bmin + bmax) * 0.5f, cs))
                        draw->AddCircleFilled(ImVec2(cs.x, cs.y), 2.f, color);
                    continue;
                }

                const uVec3 &center = actor.world_transform.position;
                if (local_pos.DistTo(center) > DRAW_DIST_OTHER) continue;

                uVec3 he{};
                switch (actor.type) {
                    case PxGeometryType::eBOX: he = actor.half_extents;
                        break;
                    case PxGeometryType::eSPHERE: he = {actor.radius, actor.radius, actor.radius};
                        break;
                    case PxGeometryType::eCAPSULE: he = {actor.half_height + actor.radius, actor.radius, actor.radius};
                        break;
                    default: continue;
                }

                if (!std::isfinite(he.x) || !std::isfinite(he.y) || !std::isfinite(he.z)) continue;
                if (he.x < 1e-4f || he.y < 1e-4f || he.z < 1e-4f) continue;
                if (he.x > MAX_EXTENT || he.y > MAX_EXTENT || he.z > MAX_EXTENT) continue;

                const bool use_obb = (actor.type == PxGeometryType::eBOX || actor.type == PxGeometryType::eCAPSULE);
                uVec3 corners[8];
                for (int i = 0; i < 8; ++i) {
                    const uVec3 local = {kSigns[i][0] * he.x, kSigns[i][1] * he.y, kSigns[i][2] * he.z};
                    corners[i] = use_obb ? actor.world_transform.TransformPoint(local) : center + local;
                }
                DrawWireBox(corners, color, line_w);

                uVec2 cs{};
                if (Project(center, cs))
                    draw->AddCircleFilled(ImVec2(cs.x, cs.y), is_static ? 2.f : 3.f, color);
            }
        };

        DrawList(g_static_actors, true);
        DrawList(g_dynamic_actors, false);
    }

    inline auto DrawEntityBoxes(ImDrawList *draw, const uVec3 &local_pos,
                                ImColor player_color, ImColor zombie_color,
                                float max_dist = 150.f) -> void {
        std::shared_ptr<std::vector<actor_info_t> > d_ptr;
        {
            std::lock_guard lock(g_actors_mutex);
            d_ptr = g_dynamic_actors;
        }
        if (!d_ptr) return;

        const float sw = global::screen_size.x;
        const float sh = global::screen_size.y;

        auto Project = [&](const uVec3 &world, uVec2 &out) -> bool {
            uVec2 cs{};
            if (!WorldToScreen(world, cs)) return false;
            if (!std::isfinite(cs.x) || !std::isfinite(cs.y)) return false;
            out = cs;
            return true;
        };

        static constexpr int kSigns[8][3] = {
            {-1, -1, -1}, {1, -1, -1}, {-1, 1, -1}, {1, 1, -1},
            {-1, -1, 1}, {1, -1, 1}, {-1, 1, 1}, {1, 1, 1}
        };
        static constexpr int kEdges[12][2] = {
            {0, 1}, {1, 3}, {3, 2}, {2, 0},
            {4, 5}, {5, 7}, {7, 6}, {6, 4},
            {0, 4}, {1, 5}, {2, 6}, {3, 7}
        };

        auto DrawWireBox = [&](const uVec3 corners[8], ImColor color) {
            uVec2 c2d[8];
            bool vis[8];
            int n = 0;
            for (int i = 0; i < 8; ++i) {
                vis[i] = Project(corners[i], c2d[i]);
                if (vis[i]) ++n;
            }
            if (!n) return;
            for (const auto &e: kEdges) {
                if (!vis[e[0]] || !vis[e[1]]) continue;
                const uVec2 &a = c2d[e[0]], &b = c2d[e[1]];
                if (std::abs(a.x - b.x) > sw * 2.f || std::abs(a.y - b.y) > sh * 2.f) continue;
                draw->AddLine(ImVec2(a.x, a.y), ImVec2(b.x, b.y), color, 1.5f);
            }
        };

        for (const auto &actor: *d_ptr) {
            if (actor.type != PxGeometryType::eCAPSULE) continue;

            const uVec3 &center = actor.world_transform.position;
            if (local_pos.DistTo(center) > max_dist) continue;

            printf("[PhysX Capsule] r=%.4f hh=%.4f pos=(%.1f %.1f %.1f) tag=%d",
                   actor.radius, actor.half_height,
                   center.x, center.y, center.z,
                   (int) actor.tag);
        }
    }
} // namespace unturned::sdk::physx
#endif // UNTURNED_PHYSX_H