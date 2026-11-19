#include <windows.h>
#include <xmmintrin.h>

namespace ECBase {
template<class T> class ECDynArray {
public:
    char pad0[0x10];
    void ReserveIfAboveSize(unsigned int n);
};
}

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x258];
    unsigned char field258;
};

namespace SpeedTree {
void __cdecl SetAllocator();
}

namespace GraphicsStructures {
class SpeedTreeLibrary {
public:
    char pad0[0x21c];
    SpeedTreeLibrary();
};
}

class Stub {
public:
    void SetDword_0x64(void* p);
};

namespace Graphics {
class UmbraScene {
public:
    char pad0[0x4c];
    unsigned char field4C;
};
class ISceneInstance {
public:
    char pad0[0xd4];
    UmbraScene* umbraScene;
};
}

namespace EC {

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c) : x(a), y(b), z(c) {}
};

class ChunkManager {
public:
    char pad0[0x74];
    unsigned char field74;
    char pad1[0x7C - 0x75];
    int layoutType;
    char pad2[0x4E0 - 0x80];
    Graphics::ISceneInstance* scene4E0;
    int field4E4;
    ECBase::ECDynArray<unsigned char> viewers4E8;
    ECBase::ECDynArray<unsigned char> field4F8;
    char pad3[0x510 - 0x508];
    unsigned char flag510;
    char pad4[0x520 - 0x511];
    Vec4 field520;
    char pad5[0x534 - 0x530];
    void* field534;
    char pad6[0x561 - 0x538];
    unsigned char field561;

    static ChunkManager* s_instance;
    void Initialize(Graphics::ISceneInstance* scene);
    void LoadExteriorChunks();
    void LoadInteriorRooms();
};
}

EC::ChunkManager* EC::ChunkManager::s_instance;

// FUNCTION: 0x005C9690
void EC::ChunkManager::Initialize(Graphics::ISceneInstance* scene)
{
    EclipseGame* game = EclipseGame::Get();
    unsigned char b = game->field258;
    field561 = b;
    scene4E0 = scene;
    s_instance = this;
    viewers4E8.ReserveIfAboveSize(3);
    field4F8.ReserveIfAboveSize(2);
    Vec4 zero(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&field520.x, _mm_load_ps(&zero.x));
    field4E4 = 0;
    ((Stub*)scene4E0)->SetDword_0x64(this);
    int lt = layoutType;
    if (lt == 1) {
        SpeedTree::SetAllocator();
        field534 = new GraphicsStructures::SpeedTreeLibrary();
        LoadExteriorChunks();
    } else {
        LoadInteriorRooms();
    }
    scene4E0->umbraScene->field4C = field74;
    flag510 = 1;
}
