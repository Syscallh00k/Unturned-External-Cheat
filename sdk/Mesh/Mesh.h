#ifndef UNTURNED_MESH_H
#define UNTURNED_MESH_H

namespace unturned::sdk {
    // Packed RGBA color (byte format, first SetColors overload)
    struct Color32 {
        std::uint8_t r, g, b, a;
    };

    // Float RGBA color (second SetColors overload - ColorRGBAf)
    struct ColorRGBAf {
        float r, g, b, a;
    };

    class Mesh {
    public:
        static Mesh *FromAddress(std::uint64_t address) {
            return drv->Read<Mesh *>(address + 0x10);
        }

        [[nodiscard]] std::uint64_t GetMeshData() {
            if (!(std::uint64_t) this)
                return {};
            return drv->Read<std::uint64_t>((std::uint64_t) this + 0x38);
        }

        [[nodiscard]] std::uint32_t GetVertexCount() {
            std::uint64_t meshData = GetMeshData();
            if (!meshData)
                return {};
            return drv->Read<std::uint32_t>(meshData + 0x78);
        }

        [[nodiscard]] bool HasColorChannel() {
            std::uint64_t meshData = GetMeshData();
            if (!meshData)
                return false;
            std::uint8_t fmt = drv->Read<std::uint8_t>(meshData + 0x16);
            std::uint8_t flags = drv->Read<std::uint8_t>(meshData + 0x17);
            return fmt == 2 && (flags & 0xF) >= 4;
        }

        [[nodiscard]] std::uint64_t GetColorBufferAddress() {
            std::uint64_t meshData = GetMeshData();
            if (!meshData || !HasColorChannel())
                return {};

            std::uint64_t vertexBuffer = drv->Read<std::uint64_t>(meshData + 0xA0);
            if (!vertexBuffer)
                return {};

            std::uint8_t streamIdx = drv->Read<std::uint8_t>(meshData + 0x14);
            std::uint8_t vertexOffset = drv->Read<std::uint8_t>(meshData + 0x15);
            std::uint32_t streamBase = drv->Read<std::uint32_t>(meshData + 0x44 + (12 * streamIdx));

            return vertexBuffer + vertexOffset + streamBase;
        }

        [[nodiscard]] std::uint32_t GetColorStride() {
            std::uint64_t meshData = GetMeshData();
            if (!meshData)
                return 4; // fallback
            std::uint8_t streamIdx = drv->Read<std::uint8_t>(meshData + 0x14);
            return drv->Read<std::uint32_t>(meshData + 0x48 + (12 * streamIdx));
        }

        bool SetColorAllVertices(Color32 color) {
            std::uint64_t colorBuf = GetColorBufferAddress();
            if (!colorBuf)
                return false;

            std::uint32_t count = GetVertexCount();
            std::uint32_t stride = GetColorStride();
            std::uint32_t packed = (color.r) | (color.g << 8) | (color.b << 16) | (color.a << 24);

            for (std::uint32_t i = 0; i < count; i++)
                drv->Write<std::uint32_t>(colorBuf + (i * stride), packed);

            // dirtyFlags |= 1 (mirrors *(_DWORD *)(a1 + 148) |= 1u)
            std::uint32_t dirty = drv->Read<std::uint32_t>((std::uint64_t) this + 0x94);
            drv->Write<std::uint32_t>((std::uint64_t) this + 0x94, dirty | 1u);

            return true;
        }

        bool SetColorAllVerticesF(ColorRGBAf color) {
            std::uint64_t colorBuf = GetColorBufferAddress();
            if (!colorBuf)
                return false;

            std::uint32_t count = GetVertexCount();
            std::uint32_t stride = GetColorStride();

            for (std::uint32_t i = 0; i < count; i++) {
                std::uint64_t addr = colorBuf + (i * stride);
                drv->Write<float>(addr + 0x00, color.r);
                drv->Write<float>(addr + 0x04, color.g);
                drv->Write<float>(addr + 0x08, color.b);
                drv->Write<float>(addr + 0x0C, color.a);
            }

            std::uint32_t dirty = drv->Read<std::uint32_t>((std::uint64_t) this + 0x94);
            drv->Write<std::uint32_t>((std::uint64_t) this + 0x94, dirty | 1u);

            return true;
        }
    };
}
#endif //UNTURNED_MESH_H