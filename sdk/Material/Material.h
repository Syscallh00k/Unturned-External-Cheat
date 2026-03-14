#ifndef UNTURNED_MATERIAL_H
#define UNTURNED_MATERIAL_H

namespace unturned::sdk {
    struct ColorRGBA {
        float r, g, b, a;
    };

    class Material {
    public:
        std::uint8_t pad_0x00[0x08]; // +0x00  vtable + padding
        std::uint32_t instanceID; // +0x08
        std::uint8_t pad_0x0C[0x04]; // +0x0C  object flags (>>21 for hierarchy)
        std::uint8_t pad_0x10[0x28]; // +0x10
        std::uint32_t shaderID; // +0x38  (offset 14 as DWORD)
        std::uint32_t customRenderQueue; // +0x3C  (offset 15 as DWORD)
        std::uint8_t pad_0x40[0x08]; // +0x40
        std::uint64_t textureMap; // +0x48  (RB tree, texture properties)
        std::uint8_t pad_0x50[0x28]; // +0x50
        std::uint64_t colorVectorMap; // +0x78  (RB tree, color/vector properties)
        std::uint8_t pad_0x80[0x58]; // +0x80
        std::uint16_t dirtyFlags; // +0xD8  (set to 257 / 0x101 on CB change)
        std::uint8_t propertiesDirty; // +0xD9  (set to 1 after SetColor)
        std::uint8_t pad_0xDA[0x06]; // +0xDA
        structs::SharedMaterialData *sharedData; // +0xE0  (+224, QWORD at offset 28)

        bool SetColorDirect(ColorRGBA color, std::uint32_t targetPropertyID = 0) {
            if (!(std::uint64_t) this)
                return false;

            std::uint64_t treeRoot = drv->Read<std::uint64_t>((std::uint64_t) this + 0x78);
            if (!treeRoot)
                return false;

            std::uint64_t node = drv->Read<std::uint64_t>(treeRoot + 0x08);
            if (!node)
                return false;

            std::uint64_t current = drv->Read<std::uint64_t>(node);
            bool patched = false;

            while (current && current != treeRoot) {
                std::uint8_t isNil = drv->Read<std::uint8_t>(current + 0x19);
                if (isNil)
                    break;

                std::uint32_t propID = drv->Read<std::uint32_t>(current + 0x1C);

                if (targetPropertyID == 0 || propID == targetPropertyID) {
                    drv->Write<float>(current + 0x20, color.r);
                    drv->Write<float>(current + 0x24, color.g);
                    drv->Write<float>(current + 0x28, color.b);
                    drv->Write<float>(current + 0x2C, color.a);
                    patched = true;

                    drv->Write<std::uint8_t>((std::uint64_t) this + 0xD9, 1);
                }

                std::uint64_t right = drv->Read<std::uint64_t>(current + 0x10);
                std::uint8_t rightNil = right ? drv->Read<std::uint8_t>(right + 0x19) : 1;
                if (!rightNil) {
                    current = right;
                    while (true) {
                        std::uint64_t left = drv->Read<std::uint64_t>(current);
                        std::uint8_t leftNil = left ? drv->Read<std::uint8_t>(left + 0x19) : 1;
                        if (leftNil) break;
                        current = left;
                    }
                } else {
                    std::uint64_t parent = drv->Read<std::uint64_t>(current + 0x08);
                    while (parent && parent != treeRoot) {
                        std::uint64_t parentRight = drv->Read<std::uint64_t>(parent + 0x10);
                        if (current != parentRight) break;
                        current = parent;
                        parent = drv->Read<std::uint64_t>(current + 0x08);
                    }
                    current = parent;
                }
            }

            return patched;
        }

        [[nodiscard]] structs::SharedMaterialData *GetSharedData() {
            return drv->Read<structs::SharedMaterialData *>((std::uint64_t) this + 0xE0);
        }

        [[nodiscard]] std::uint32_t GetShaderID() {
            return drv->Read<std::uint32_t>((std::uint64_t) this + 0x38);
        }

        void SetShaderID(std::uint32_t id) {
            drv->Write<std::uint32_t>((std::uint64_t) this + 0x38, id);
        }

        [[nodiscard]] std::uint32_t GetCustomRenderQueue() {
            return drv->Read<std::uint32_t>((std::uint64_t) this + 0x3C);
        }

        void SetCustomRenderQueue(std::uint32_t queue) {
            drv->Write<std::uint32_t>((std::uint64_t) this + 0x3C, queue);
        }
    };
}
#endif //UNTURNED_MATERIAL_H
