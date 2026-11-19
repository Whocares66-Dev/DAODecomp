// Candidate for 0x006C28B0 CameraRig::IsSphereClear.

class World {
public:
    class __declspec(align(16)) HitResult {
    public:
        float unk0;
        float unk4;
        float unk8;
        int unkC;
        int unk10;
        int unk14;
        char unk18;
        int unk1C;
        int unk20[4];
        HitResult();
    };
    bool OverlapSphereNearest(World::HitResult* outPos, void* centre, float radius, unsigned int mask);
};

class ClientExoApp {
public:
    char pad0[0x10C];
    World* world;
};

extern ClientExoApp* g_clientExoApp;

class CameraRig {
public:
    bool IsSphereClear(void* position, bool wide);
};

// FUNCTION: 0x006C28B0
bool CameraRig::IsSphereClear(void* position, bool wide)
{
    static float s_wideRadiusScale = 10.0f;
    bool result = false;
    World* world = g_clientExoApp->world;
    if (world != 0) {
        float radius = 0.25f;
        if (wide) {
            radius = s_wideRadiusScale * 0.25;
        }
        World::HitResult hit;
        result = world->OverlapSphereNearest(&hit, position, radius, 0x1024);
    }
    return result == false;
}
