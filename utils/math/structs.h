#ifndef UNTURNED_STRUCTS_H
#define UNTURNED_STRUCTS_H

namespace unturned {
    namespace structs {
        struct ItemSorted {
            std::string name;
            std::string rarity;
            std::string type;
            int id, amount, durability;
        };

        struct SharedMaterialData {
            std::uint8_t  pad_0x00[0x0C];
            std::uint32_t refCount;
            std::uint64_t propertiesPtr;
            std::uint8_t  pad_0x18[0x48];
            std::uint64_t shaderPropertySheet;
            std::uint8_t  pad_0x68[0x108];
            std::uint8_t  flags;
            std::uint8_t  pad_0x179[0x187];
            std::uint64_t gfxBuffer;
            std::uint8_t  pad_0x308[0x02];
            std::uint8_t  gpuDirty;
        };

        struct MaterialInfo {
            std::uint32_t id;
            std::uint64_t pointer;
            std::string   name;
        };

        struct MatEntry {
            uint32_t id;
            uint64_t smr;
            int slot;
        };

        struct MaterialEntry {
            uint32_t ObjectFlags;
            uint32_t Padding;
            uint64_t MaterialObjectPtr;
        };

        struct RuntimeTypeInfo {
            uint32_t Hash;
            uint32_t Padding;
            uint64_t TypeNamePtr;
            uint64_t RTTIPtr;
        };

        struct TypeManagerHashMap {
            uint64_t HashTablePtr;
            uint32_t HashMask;
            uint32_t Count;
        };

        struct RTTIData {
            char     Pad0[0x30];
            uint32_t TypeID;
            char     Pad1[0x4];
            uint32_t BaseClassID;
        };

        struct TypeObjectSet {
            uint64_t RootListPtr;
            uint32_t Capacity;
            uint32_t ObjectCount;
        };

        struct UnityMaterial {
            char     Pad0[0x8];
            uint32_t MaterialID;
            char     Pad1[0x24];
            uint64_t NamePtr;
        };

        enum ChamOptions : int{
            RAINBOW,
            BLUR,
            GREENGLOW,
            WHITE,
            SOULCRYSTALRED,
            GHOST,
            BIGBOOM,
            GREENGLASS,
            SKELETON,
            ORANGEHOLO,
            MATRIX,
            PINK
        };

        enum EPlayerSkillset : int {
            // Token: 0x04001E76 RID: 7798
            NONE,
            // Token: 0x04001E77 RID: 7799
            FIRE,
            // Token: 0x04001E78 RID: 7800
            POLICE,
            // Token: 0x04001E79 RID: 7801
            ARMY,
            // Token: 0x04001E7A RID: 7802
            FARM,
            // Token: 0x04001E7B RID: 7803
            FISH,
            // Token: 0x04001E7C RID: 7804
            CAMP,
            // Token: 0x04001E7D RID: 7805
            WORK,
            // Token: 0x04001E7E RID: 7806
            CHEF,
            // Token: 0x04001E7F RID: 7807
            THIEF,
            // Token: 0x04001E80 RID: 7808
            MEDIC
        };

        enum ELevelType : int {
            // Token: 0x04001559 RID: 5465
            SURVIVAL,
            // Token: 0x0400155A RID: 5466
            HORDE,
            // Token: 0x0400155B RID: 5467
            ARENA
        };

        enum ELimb : int {
            // Token: 0x04000FDF RID: 4063
            LEFT_FOOT,
            // Token: 0x04000FE0 RID: 4064
            LEFT_LEG,
            // Token: 0x04000FE1 RID: 4065
            RIGHT_FOOT,
            // Token: 0x04000FE2 RID: 4066
            RIGHT_LEG,
            // Token: 0x04000FE3 RID: 4067
            LEFT_HAND,
            // Token: 0x04000FE4 RID: 4068
            LEFT_ARM,
            // Token: 0x04000FE5 RID: 4069
            RIGHT_HAND,
            // Token: 0x04000FE6 RID: 4070
            RIGHT_ARM,
            // Token: 0x04000FE7 RID: 4071
            LEFT_BACK,
            // Token: 0x04000FE8 RID: 4072
            RIGHT_BACK,
            // Token: 0x04000FE9 RID: 4073
            LEFT_FRONT,
            // Token: 0x04000FEA RID: 4074
            RIGHT_FRONT,
            // Token: 0x04000FEB RID: 4075
            SPINE,
            // Token: 0x04000FEC RID: 4076
            SKULL
        };

        enum EPlayerTemperature : int {
            // Token: 0x04001EAC RID: 7852
            FREEZING,
            // Token: 0x04001EAD RID: 7853
            COLD,
            // Token: 0x04001EAE RID: 7854
            WARM,
            // Token: 0x04001EAF RID: 7855
            BURNING,
            // Token: 0x04001EB0 RID: 7856
            NONEa,
            // Token: 0x04001EB1 RID: 7857
            COVERED,
            // Token: 0x04001EB2 RID: 7858
            ACID
        };

        enum EPlayerHeight : int {
            // Token: 0x040021DB RID: 8667
            STAND,
            // Token: 0x040021DC RID: 8668
            CROUCH,
            // Token: 0x040021DD RID: 8669
            PRONE
        };

        enum EPlayerPerspective : int {
            // Token: 0x04001E70 RID: 7792
            FIRST,
            // Token: 0x04001E71 RID: 7793
            THIRD
        };

        enum EItemRarity : int {
            // Token: 0x0400081D RID: 2077
            COMMON,
            // Token: 0x0400081E RID: 2078
            UNCOMMON,
            // Token: 0x0400081F RID: 2079
            RARE,
            // Token: 0x04000820 RID: 2080
            EPIC,
            // Token: 0x04000821 RID: 2081
            LEGENDARY,
            // Token: 0x04000822 RID: 2082
            MYTHICAL
        };

        enum EItemType : int {
            // Token: 0x04000824 RID: 2084
            HAT,
            // Token: 0x04000825 RID: 2085
            PANTS,
            // Token: 0x04000826 RID: 2086
            SHIRT,
            // Token: 0x04000827 RID: 2087
            MASK,
            // Token: 0x04000828 RID: 2088
            BACKPACK,
            // Token: 0x04000829 RID: 2089
            VEST,
            // Token: 0x0400082A RID: 2090
            GLASSES,
            // Token: 0x0400082B RID: 2091
            GUN,
            // Token: 0x0400082C RID: 2092
            SIGHT,
            // Token: 0x0400082D RID: 2093
            TACTICAL,
            // Token: 0x0400082E RID: 2094
            GRIP,
            // Token: 0x0400082F RID: 2095
            BARREL,
            // Token: 0x04000830 RID: 2096
            MAGAZINE,
            // Token: 0x04000831 RID: 2097
            FOOD,
            // Token: 0x04000832 RID: 2098
            WATER,
            // Token: 0x04000833 RID: 2099
            MEDICAL,
            // Token: 0x04000834 RID: 2100
            MELEE,
            // Token: 0x04000835 RID: 2101
            FUEL,
            // Token: 0x04000836 RID: 2102
            TOOL,
            // Token: 0x04000837 RID: 2103
            BARRICADE,
            // Token: 0x04000838 RID: 2104
            STORAGE,
            // Token: 0x04000839 RID: 2105
            BEACON,
            // Token: 0x0400083A RID: 2106
            aFARM,
            // Token: 0x0400083B RID: 2107
            TRAP,
            // Token: 0x0400083C RID: 2108
            STRUCTURE,
            // Token: 0x0400083D RID: 2109
            SUPPLY,
            // Token: 0x0400083E RID: 2110
            THROWABLE,
            // Token: 0x0400083F RID: 2111
            GROWER,
            // Token: 0x04000840 RID: 2112
            OPTIC,
            // Token: 0x04000841 RID: 2113
            REFILL,
            // Token: 0x04000842 RID: 2114
            FISHER,
            // Token: 0x04000843 RID: 2115
            CLOUD,
            // Token: 0x04000844 RID: 2116
            MAP,
            // Token: 0x04000845 RID: 2117
            KEY,
            // Token: 0x04000846 RID: 2118
            BOX,
            // Token: 0x04000847 RID: 2119
            ARREST_START,
            // Token: 0x04000848 RID: 2120
            ARREST_END,
            // Token: 0x04000849 RID: 2121
            TANK,
            // Token: 0x0400084A RID: 2122
            GENERATOR,
            // Token: 0x0400084B RID: 2123
            DETONATOR,
            // Token: 0x0400084C RID: 2124
            CHARGE,
            // Token: 0x0400084D RID: 2125
            LIBRARY,
            // Token: 0x0400084E RID: 2126
            FILTER,
            // Token: 0x0400084F RID: 2127
            SENTRY,
            // Token: 0x04000850 RID: 2128
            VEHICLE_REPAIR_TOOL,
            // Token: 0x04000851 RID: 2129
            TIRE,
            // Token: 0x04000852 RID: 2130
            COMPASS,
            // Token: 0x04000853 RID: 2131
            OIL_PUMP,
            // Token: 0x04000854 RID: 2132
            VEHICLE_PAINT_TOOL,
            // Token: 0x04000855 RID: 2133
            VEHICLE_LOCKPICK_TOOL
        };

        enum ESlotType : int {
            /// <summary>
            /// Cannot be placed in primary nor secondary slots, but can be equipped from bag.
            /// </summary>
            // Token: 0x040014D4 RID: 5332
            NONEb,
            /// <summary>
                /// Can be placed in primary slot, but cannot be equipped in secondary or bag.
                /// </summary>
            // Token: 0x040014D5 RID: 5333
            PRIMARY,
            /// <summary>
                /// Can be placed in primary or secondary slot, but cannot be equipped from bag.
                /// </summary>
            // Token: 0x040014D6 RID: 5334
            SECONDARY,
            /// <summary>
                /// Only used by NPCs.
                /// </summary>
            // Token: 0x040014D7 RID: 5335
            TERTIARY,
            /// <summary>
                /// Can be placed in primary, secondary, or equipped while in bag.
                /// </summary>
            // Token: 0x040014D8 RID: 5336
            ANY
        };

        enum EPlayerGesture : int {
            // Token: 0x04001DCC RID: 7628
            NONEc,
            // Token: 0x04001DCD RID: 7629
            INVENTORY_START,
            // Token: 0x04001DCE RID: 7630
            INVENTORY_STOP,
            // Token: 0x04001DCF RID: 7631
            PICKUP,
            // Token: 0x04001DD0 RID: 7632
            PUNCH_LEFT,
            // Token: 0x04001DD1 RID: 7633
            PUNCH_RIGHT,
            // Token: 0x04001DD2 RID: 7634
            SURRENDER_START,
            // Token: 0x04001DD3 RID: 7635
            SURRENDER_STOP,
            // Token: 0x04001DD4 RID: 7636
            POINT,
            // Token: 0x04001DD5 RID: 7637
            WAVE,
            // Token: 0x04001DD6 RID: 7638
            SALUTE,
            // Token: 0x04001DD7 RID: 7639
            aARREST_START,
            // Token: 0x04001DD8 RID: 7640
            ARREST_STOP,
            // Token: 0x04001DD9 RID: 7641
            REST_START,
            // Token: 0x04001DDA RID: 7642
            REST_STOP,
            // Token: 0x04001DDB RID: 7643
            FACEPALM,
            // Token: 0x04001DDC RID: 7644
            T_POSE_START,
            // Token: 0x04001DDD RID: 7645
            T_POSE_STOP
        };

        enum EZombieSpeciality : int {
            // Token: 0x040035C4 RID: 13764
            cNONE,
            // Token: 0x040035C5 RID: 13765
            NORMAL,
            // Token: 0x040035C6 RID: 13766
            MEGA,
            // Token: 0x040035C7 RID: 13767
            CRAWLER,
            // Token: 0x040035C8 RID: 13768
            SPRINTER,
            // Token: 0x040035C9 RID: 13769
            FLANKER_FRIENDLY,
            // Token: 0x040035CA RID: 13770
            FLANKER_STALK,
            // Token: 0x040035CB RID: 13771
            BURNER,
            // Token: 0x040035CC RID: 13772
            ACIDd,
            // Token: 0x040035CD RID: 13773
            BOSS_ELECTRIC,
            // Token: 0x040035CE RID: 13774
            BOSS_WIND,
            // Token: 0x040035CF RID: 13775
            BOSS_FIRE,
            // Token: 0x040035D0 RID: 13776
            BOSS_ALL,
            // Token: 0x040035D1 RID: 13777
            BOSS_MAGMA,
            // Token: 0x040035D2 RID: 13778
            SPIRIT,
            // Token: 0x040035D3 RID: 13779
            BOSS_SPIRIT,
            // Token: 0x040035D4 RID: 13780
            BOSS_NUCLEAR,
            /// <summary>
                /// Crossover from Dying Light. Only spawns during night. Explodes into fire at dawn.
                /// </summary>
            // Token: 0x040035D5 RID: 13781
            DL_RED_VOLATILE,
            /// <summary>
                /// Crossover from Dying Light. Only spawns during night. Explodes into fire at dawn.
                /// </summary>
            // Token: 0x040035D6 RID: 13782
            DL_BLUE_VOLATILE,
            /// <summary>
                /// Elver endgame boss with reduced bullet damage and wind zombie stomping attacks.
                /// </summary>
            // Token: 0x040035D7 RID: 13783
            BOSS_ELVER_STOMPER,
            /// <summary>
                /// Kuwait final boss with increased rock throwing, damage players inside vehicle (turrets), and flashbangs.
                /// </summary>
            // Token: 0x040035D8 RID: 13784
            BOSS_KUWAIT,
            /// <summary>
                /// Buak boss types have a red-eyed flashbang effect.
                /// </summary>
            // Token: 0x040035D9 RID: 13785
            BOSS_BUAK_ELECTRIC,
            // Token: 0x040035DA RID: 13786
            BOSS_BUAK_WIND,
            // Token: 0x040035DB RID: 13787
            BOSS_BUAK_FIRE,
            // Token: 0x040035DC RID: 13788
            BOSS_BUAK_FINAL
        };

        namespace BoundBones {
            std::array<int, 11> zombie_bones = {
                0, 2, 6, 5, 8, 7, 13, 17, 12, 16, 23
            };

            std::array<int, 12> player_bones = {
                27, 9, 6, 10, 16, 19, 15, 18, 11, 23, 22, 35
            };

            std::array<int, 3> animal_bones = {
                3, 6, 9
            };
        }

        enum class ZombieBone : int {
            Root = 0,
            Pelvis = 1,
            Right_Leg = 2,
            Left_Hip = 5,
            Right_Hip = 8,
            Left_Leg = 6,
            Spine = 7,
            Chest = 20,
            Left_Shoulder = 12,
            Right_Shoulder = 16,
            Left_Arm = 13,
            Right_Arm = 17,
            Neck = 21,
            Skull = 23,
            Left_Side = 14,
            Right_Side = 18,
            Lower_Back = 28,
            Foot = 22,
            Bottom = 29,
        };

        enum class PlayerBone : int {
            Left_Foot = 27,
            Left_Leg = 9,
            Left_Hip = 10,
            Right_Foot = 2,
            Right_Leg = 6,
            Right_Hip = 16,
            Pelvis = 32,
            Hip_Left = 8,
            Hip_Right = 5,
            Spine = 25,
            Chest = 23,
            Upper_Chest_L = 24,
            Upper_Chest_R = 26,
            Left_Shoulder = 18,
            Left_Arm = 19,
            Left_Hand = 20,
            Right_Shoulder = 11,
            Right_Arm = 15,
            Right_Hand = 7,
            Neck = 49,
            Skull = 22,
            top_head = 35,
            weapon_barrel = 67
        };
    }
}
#endif //UNTURNED_STRUCTS_H