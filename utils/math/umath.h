#ifndef UNTURNED_UMATH_H
#define UNTURNED_UMATH_H

namespace unturned {
    struct uVec3 {
        float x, y, z;

        uVec3 operator*(float rhs) const;

        uVec3 operator+(const uVec3 &rhs) const { return {x + rhs.x, y + rhs.y, z + rhs.z}; }
        uVec3 operator-(const uVec3 &rhs) const { return {x - rhs.x, y - rhs.y, z - rhs.z}; }
        uVec3 operator*(const uVec3 &rhs) const { return {x * rhs.x, y * rhs.y, z * rhs.z}; }
        uVec3 operator/(const uVec3 &rhs) const { return {x / rhs.x, y / rhs.y, z / rhs.z}; }
        uVec3 operator-() const { return {-x, -y, -z}; }
        bool operator==(const uVec3 &rhs) const { return x == rhs.x && y == rhs.y && z == rhs.z; }
        bool operator!=(const uVec3 &rhs) const { return !(*this == rhs); }

        auto Normalized() const -> uVec3 {
            float len = sqrtf(x * x + y * y + z * z);
            return {x / len, y / len, z / len};
        }

        auto Length() const -> double {
            return sqrt(x * x + y * y + z * z);
        }

        auto LengthSqr() const -> float {
            return x * x + y * y + z * z;
        }

        auto Dot(const uVec3 &v) const -> float {
            return x * v.x + y * v.y + z * v.z;
        }

        auto Cross(const uVec3 &v) const -> uVec3 {
            return {y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x};
        }

        auto DistTo(const uVec3 &other) const -> float {
            return (*this - other).Length();
        }

        auto DistToSqr(const uVec3 &other) const -> float {
            return (*this - other).LengthSqr();
        }

        auto IsZero() const -> bool {
            return x == 0.f && y == 0.f && z == 0.f;
        }

        auto Lerp(const uVec3 &other, float t) const -> uVec3 {
            return {x + (other.x - x) * t, y + (other.y - y) * t, z + (other.z - z) * t};
        }

        auto ToString() const -> std::string {
            return "(" + std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z) + ")";
        }
    };

    struct uVec4 {
        float x, y, z, w;

        uVec4 operator*(float rhs) const { return {x * rhs, y * rhs, z * rhs, w * rhs}; }
        uVec4 operator+(const uVec4 &rhs) const { return {x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w}; }
        uVec4 operator-(const uVec4 &rhs) const { return {x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w}; }
        uVec4 operator/(const uVec4 &rhs) const { return {x / rhs.x, y / rhs.y, z / rhs.z, w / rhs.w}; }
        uVec4 operator-() const { return {-x, -y, -z, -w}; }
        bool operator==(const uVec4 &rhs) const { return x == rhs.x && y == rhs.y && z == rhs.z && w == rhs.w; }
        bool operator!=(const uVec4 &rhs) const { return !(*this == rhs); }

        uVec4 operator*(const uVec4 &rhs) const {
            return {
                w * rhs.x + x * rhs.w + y * rhs.z - z * rhs.y,
                w * rhs.y + y * rhs.w + z * rhs.x - x * rhs.z,
                w * rhs.z + z * rhs.w + x * rhs.y - y * rhs.x,
                w * rhs.w - x * rhs.x - y * rhs.y - z * rhs.z
            };
        }

        uVec3 operator*(const uVec3 &rhs) const {
            float x2 = this->x * 2.0f;
            float y2 = this->y * 2.0f;
            float z2 = this->z * 2.0f;
            float xx = this->x * x2;
            float yy = this->y * y2;
            float zz = this->z * z2;
            float xy = this->x * y2;
            float xz = this->x * z2;
            float yz = this->y * z2;
            float wx = this->w * x2;
            float wy = this->w * y2;
            float wz = this->w * z2;

            uVec3 res;
            res.x = (1.0f - (yy + zz)) * rhs.x + (xy - wz) * rhs.y + (xz + wy) * rhs.z;
            res.y = (xy + wz) * rhs.x + (1.0f - (xx + zz)) * rhs.y + (yz - wx) * rhs.z;
            res.z = (xz - wy) * rhs.x + (yz + wx) * rhs.y + (1.0f - (xx + yy)) * rhs.z;
            return res;
        }

        auto Conjugate() const -> uVec4 { return {-x, -y, -z, w}; }

        auto Length() const -> float {
            return sqrtf(x * x + y * y + z * z + w * w);
        }

        auto Normalized() const -> uVec4 {
            float len = Length();
            return {x / len, y / len, z / len, w / len};
        }

        auto Dot(const uVec4 &v) const -> float {
            return x * v.x + y * v.y + z * v.z + w * v.w;
        }

        auto IsIdentity() const -> bool {
            return x == 0.f && y == 0.f && z == 0.f && w == 1.f;
        }

        auto ToString() const -> std::string {
            return "(" + std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z) + ", " +
                   std::to_string(w) + ")";
        }

        auto conjugate() const -> uVec4 { return {-x, -y, -z, w}; }

        auto rotate(const uVec3 &v) const -> uVec3 { return *this * v; }

        auto rotateInv(const uVec3 &v) const -> uVec3 { return conjugate() * v; }

        auto R(const uVec3 &v) const -> uVec3 { return rotate(v); }
    };

    struct uVec2 {
        float x, y;

        uVec2 operator+(const uVec2 &rhs) const { return {x + rhs.x, y + rhs.y}; }
        uVec2 operator-(const uVec2 &rhs) const { return {x - rhs.x, y - rhs.y}; }
        uVec2 operator*(float rhs) const { return {x * rhs, y * rhs}; }
        uVec2 operator/(float rhs) const { return {x / rhs, y / rhs}; }
        bool operator==(const uVec2 &rhs) const { return x == rhs.x && y == rhs.y; }
        bool operator!=(const uVec2 &rhs) const { return !(*this == rhs); }

        auto Length() const -> float {
            return sqrtf(x * x + y * y);
        }

        auto LengthSqr() const -> float {
            return x * x + y * y;
        }

        auto DistTo(const uVec2 &other) const -> float {
            return (*this - other).Length();
        }

        auto Dot(const uVec2 &v) const -> float {
            return x * v.x + y * v.y;
        }

        auto Normalized() const -> uVec2 {
            float len = Length();
            return {x / len, y / len};
        }

        auto IsZero() const -> bool {
            return x == 0.f && y == 0.f;
        }

        auto Empty() const -> bool {
            return x < 0.1f || y < 0.1f;
        }

        auto ToString() const -> std::string {
            return "(" + std::to_string(x) + ", " + std::to_string(y) + ")";
        }
    };

    namespace global {
        uVec2 screen_size;
    }

    struct vmatrix_t {
        union {
            struct {
                float _11, _12, _13, _14;
                float _21, _22, _23, _24;
                float _31, _32, _33, _34;
                float _41, _42, _43, _44;
            };

            float m[4][4];
        };
    };

    struct camera_t {
        uVec3 position;
        vmatrix_t matrix;
        uintptr_t object;
    };

    camera_t camera;
    SRWLOCK  camera_mtx = SRWLOCK_INIT;

    uVec3 uVec3::operator*(float rhs) const { return {x * rhs, y * rhs, z * rhs}; }

    auto WorldToScreen(const uVec3 &entity_position, uVec2 &screen_position) -> bool {
        camera_t cam;
        AcquireSRWLockShared(&camera_mtx);
        cam = camera;
        ReleaseSRWLockShared(&camera_mtx);

        auto transform = uVec3{cam.matrix._14, cam.matrix._24, cam.matrix._34};
        auto right     = uVec3{cam.matrix._11, cam.matrix._21, cam.matrix._31};
        auto up        = uVec3{cam.matrix._12, cam.matrix._22, cam.matrix._32};

        auto w   = transform.Dot(entity_position) + cam.matrix._44;
        auto pos = uVec2{
            right.Dot(entity_position) + cam.matrix._41,
            up.Dot(entity_position)    + cam.matrix._42
        };

        bool ret = true;
        if (w < 0.098f) ret = false;

        screen_position = uVec2(
            (global::screen_size.x / 2) * (1 + pos.x / w),
            (global::screen_size.y / 2) * (1 - pos.y / w)
        );

        if (screen_position.x > global::screen_size.x || screen_position.y > global::screen_size.y)
            ret = false;

        return ret;
    }

    struct BoxBounds {
        float left, right, top, bottom;
        bool on_screen = false;
        uVec3 corners[8];

        bool IsEmpty() const {
            if (this->left == 0 && this->right == 0 && this->top == 0 && this->bottom == 0)
                return true;

            if (this->left == FLT_MAX || this->right == FLT_MIN || this->top == FLT_MAX || this->bottom == FLT_MIN)
                return true;

            return false;
        }

        static BoxBounds null() {
            return {0, 0, 0, 0};
        }
    };

}
#endif //UNTURNED_UMATH_H