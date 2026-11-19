struct Vec3 {
    float x, y, z;
    Vec3() : x(0), y(0), z(0) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
};

class Camera {
public:
    char pad0[0x70];
    Vec3 position;
};

class CClientExoApp {
public:
    char pad0[0x0];
    void* GetCamera();
    Vec3 GetCameraPosition();
};

// FUNCTION: 0x005D5020
Vec3 CClientExoApp::GetCameraPosition()
{
    Camera* cam = (Camera*)GetCamera();
    if (cam != 0) {
        return cam->position;
    }
    return Vec3();
}
