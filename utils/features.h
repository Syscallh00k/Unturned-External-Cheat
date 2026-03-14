#ifndef UNTURNED_FEATURES_H
#define UNTURNED_FEATURES_H

namespace unturned::features {
    namespace visuals {
        namespace players {
            bool draw_players = true;
            bool box = true;
            bool box_3d = false;
            bool follow_box = false;
            bool corner_box = false;
            bool filled_box = false;
            bool distance = true;
            bool username = true;
            bool held_item = true;
            bool health_bar = true;
            bool view_angles = true;
            bool chams = false;
            float max_distance = 500.0f;
            float expansion = 3.0f;

            const char* material_names[] = {
                "Rainbow", "Blur (Through Walls)", "Red Glow", "White (Through Walls)","Soul Crystal Red", "Ghost", "Big Boom", "Green Glass",
                 "Skeleton", "Orange Holo", "Toxic Waste", "NULL"
            };
            int material_selection = 0;
            std::uint64_t material_id = 0;

            namespace local_player {
                const char* hmaterial_names[] = {
                    "Rainbow", "Blur (Through Walls)", "Red Glow", "White (Through Walls)","Soul Crystal Red", "Ghost", "Big Boom", "Green Glass",
                    "Skeleton", "Orange Holo", "Toxic Waste", "NULL"
                };
                const char* bmaterial_names[] = {
                    "Rainbow", "Blur (Through Walls)", "Red Glow", "White (Through Walls)","Soul Crystal Red", "Ghost", "Big Boom", "Green Glass",
                    "Skeleton", "Orange Holo", "Toxic Waste", "NULL"
                };
                const char* wmaterial_names[] = {
                    "Rainbow", "Blur (Through Walls)", "Red Glow", "White (Through Walls)","Soul Crystal Red", "Ghost", "Big Boom", "Green Glass",
                    "Skeleton", "Orange Holo", "Toxic Waste", "NULL"
                };

                int material_selection = 0;
                int hand_material_selection = 0;
                int weapon_material_selection = 0;
                std::uint64_t material_id = 0;
                std::uint64_t hand_material_id = 0;
                std::uint64_t weapon_material_id = 0;
                bool chams = false;
                bool weapon_chams = true;
                bool hand_chams = false;
            }

            namespace colors {
                float box[4] = {255, 255, 255, 255};
                float distance[4] = {255, 255, 255, 255};
                float username[4] = {255, 255, 255, 255};
                float held_item[4] = {255, 255, 255, 255};
                float view_angles[4] = {255, 255, 255, 255};
            }
        }

        namespace zombies {
            bool draw_zombies = true;
            bool box = false;
            bool corner_box = false;
            bool box_3d = false;
            bool follow_box = true;
            bool filled_box = false;
            bool distance = true;
            bool health_bar = true;
            bool view_angles = true;
            bool chams = true;
            float max_distance = 125.0f;
            float expansion = 3.0f;

            const char* material_names[] = {
                "Rainbow", "Blur (Through Walls)", "Red Glow", "White (Through Walls)","Soul Crystal Red", "Ghost", "Big Boom", "Green Glass",
                "Skeleton", "Orange Holo", "Toxic Waste", "NULL"
            };
            int material_selection = 0;
            std::uint64_t material_id = 0;

            namespace colors {
                float box[4] = {255, 255, 255, 255};
                float distance[4] = {255, 255, 255, 255};
                float view_angles[4] = {255, 255, 255, 255};
            }
        }

        namespace items {
            bool draw_items = false;
            bool name = false;
            bool distance = false;
            bool durability = false;
            bool amount = false;
            bool type = false;
            bool rarity = false;
            float max_distance = 125.0f;

            const char *item_types_str[] = {
                "Arrest_End", "Arrest_Start", "Backpack",
                "Barrel", "Barricade", "Beacon",
                "Box", "Charge", "Cloud",
                "Compass", "Detonator", "Farm",
                "Filter", "Fisher", "Food",
                "Fuel", "Generator", "Glasses",
                "Grip", "Grower", "Gun",
                "Hat", "Key", "Library",
                "Magazine", "Map", "Mask",
                "Medical", "Melee", "Oil_Pump",
                "Optic", "Pants", "Refill",
                "Sentry", "Shirt", "Sight",
                "Storage", "Structure", "Supply",
                "Tactical", "Tank", "Throwable",
                "Tire", "Tool", "Trap",
                "Vehicle_Lockpick_Tool", "Vehicle_Paint_Tool", "Vehicle_Repair_Tool",
                "Vest", "Water",
            };

            int item_types_selected[] = {
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            };

            namespace colors {
                float top_line[4] = {255, 255, 255, 255};
                float bottom_line[4] = {255, 255, 255, 255};
            }
        }

        namespace animals {
            bool draw_animals = false;
            bool box = false;
            bool box_3d = false;
            bool corner_box = true;
            bool filled_box = true;
            bool distance = true;
            bool name = true;
            bool health_bar = true;
            float max_distance = 125.0f;

            float expansion = 3.0f;

            const char* material_names[] = {
                "Rainbow", "Blur (Through Walls)", "Green Glow", "White (Through Walls)", "NULL"
            };
            int material_selection = 0;
            std::uint64_t material_id = 0;
            bool chams = true;

            namespace colors {
                float box[4] = {255, 255, 255, 255};
                float distance[4] = {255, 255, 255, 255};
                float name[4] = {255, 255, 255, 255};
            }
        }
    }

    namespace aimbot {
        bool memory = false;
        bool psilent = false;
        bool bullet_tp = false;
        bool zombies = false;
        bool fov_circle = false;
        bool target_line = false;
        bool target_text = false;
        float fov_size = 200.0f;
        float max_distance = 200.0f;

        namespace colors {
            float fov_circle[4] = {255, 255, 255, 255};
            float target_line[4] = {255, 255, 255, 255};
            float target_text[4] = {255, 255, 255, 255};
        }
    }

    namespace misc {
        bool no_recoil = false;
        bool no_scopesway = false;
        bool no_spread = false;
        bool instant_hit = false;
        bool instant_aim = false;
        bool high_accuracy = false;
        bool fast_shot = false;
        bool no_firedelay = false;
        bool no_jam = false;
        bool free_cam = false;
        bool infinite_stamina = false;
        bool fov_changer = false;
        float fov_value = 110.0f;
        bool time_changer = false;
        int time = 10;
        bool remove_rain = false;
        bool do_misc = true;
        bool remove_snow = false;
        bool super_melee = false;
        bool no_gun_restraints = false;
        bool bypass_integrity = false;
    }
}
#endif //UNTURNED_FEATURES_H
