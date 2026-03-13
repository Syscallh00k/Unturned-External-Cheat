#ifndef UNTURNED_PLAYER_H
#define UNTURNED_PLAYER_H

//fuck macros 
namespace unturned {
    namespace sdk {
        class Player final {
        public:
            [[nodiscard]] auto GetInventory() -> PlayerInventory * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_inventory"))->Offset();

                PlayerInventory *ret = drv->Read<PlayerInventory *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetThirdSpot() -> TransformInternal {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return 0;

                if (!offset)
                    offset = classes::player->FindField(xorstr_("thirdSpot"))->Offset();

                std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!raw_trans)
                    return 0;

                return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
            }

            [[nodiscard]] auto GetFirstSpot() -> TransformInternal {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return 0;

                if (!offset)
                    offset = classes::player->FindField(xorstr_("firstSpot"))->Offset();

                std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!raw_trans)
                    return 0;

                return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
            }

            [[nodiscard]] auto GetInput() -> PlayerInput * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_input"))->Offset();

                PlayerInput *ret = drv->Read<PlayerInput *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetMovement() -> PlayerMovement * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_movement"))->Offset();

                PlayerMovement *ret = drv->Read<PlayerMovement *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetInteract() -> PlayerInteract * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_interact"))->Offset();

                PlayerInteract *ret = drv->Read<PlayerInteract *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetLife() -> PlayerLife * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_life"))->Offset();

                PlayerLife *ret = drv->Read<PlayerLife *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetCharacter() -> TransformInternal {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return 0;

                if (!offset)
                    offset = classes::player_animator->FindField(xorstr_("_character"))->Offset();

                std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!raw_trans)
                    return 0;

                return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
            }

            [[nodiscard]] auto GetFirst() -> TransformInternal {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return 0;

                if (!offset)
                    offset = classes::player_animator->FindField(xorstr_("_first"))->Offset();

                std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!raw_trans)
                    return 0;

                return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
            }

            [[nodiscard]] auto GetEquipment() -> PlayerEquipment * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_equipment"))->Offset();

                PlayerEquipment *ret = drv->Read<PlayerEquipment *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetSkills() -> PlayerSkills * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_skills"))->Offset();

                PlayerSkills *ret = drv->Read<PlayerSkills *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetStance() -> PlayerStance * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_stance"))->Offset();

                PlayerStance *ret = drv->Read<PlayerStance *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetLook() -> PlayerLook * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_look"))->Offset();

                PlayerLook *ret = drv->Read<PlayerLook *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetAnimator() -> PlayerAnimator * {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return {};

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_animator"))->Offset();

                PlayerAnimator *ret = drv->Read<PlayerAnimator *>((std::uint64_t) this + offset);
                if (!ret)
                    return {};

                return ret;
            }

            [[nodiscard]] auto GetTransform() -> TransformInternal {
                static std::uint64_t offset = NULL;

                if (!(std::uint64_t) this)
                    return 0;

                if (!offset)
                    offset = classes::player->FindField(xorstr_("_character"))->Offset();

                std::uint64_t raw_trans = drv->Read<std::uint64_t>((std::uint64_t) this + offset);
                if (!raw_trans)
                    return 0;

                return TransformInternal(drv->Read<std::uint64_t>(raw_trans + 0x10));
            }
        };
    }
}

#endif //UNTURNED_PLAYER_H
