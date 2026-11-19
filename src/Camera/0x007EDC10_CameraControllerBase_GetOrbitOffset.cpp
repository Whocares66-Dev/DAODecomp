class Vector3 {
public:
    static void* FromSpherical(void* out, float radius, float yaw, float pitch);
};

class CameraRig {
public:
    char pad0[0x18];
    float measuredYaw;
    int pad1C;
    float measuredPitch;
};

class CameraControllerBase {
public:
    int unk0;
    CameraRig* rig;
    int unk8;
    float farRadius;
    void* GetOrbitOffset(void* out);
};

// FUNCTION: 0x007EDC10
void* CameraControllerBase::GetOrbitOffset(void* out) {
    CameraRig* r = rig;
    Vector3::FromSpherical(out, farRadius, r->measuredYaw, r->measuredPitch);
    return out;
}
