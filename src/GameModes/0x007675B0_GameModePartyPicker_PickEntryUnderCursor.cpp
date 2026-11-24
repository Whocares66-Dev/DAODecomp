#include <stddef.h>
#include <emmintrin.h>
extern "C" void _ReadWriteBarrier();
#include "Graphics/ISceneInstance.h"

class World {
public:
    class __declspec(align(16)) HitResult {
    public:
        int pad0[4];
        int type;
        int id;
        int pad1[(0x24 - 0x18) / 4];
        int flags;
        int pad2[(0x30 - 0x28) / 4];
        HitResult();
    };
    int Raycast(HitResult* out, int max, const Math::Vector4f* origin, const Vector3* dir, int a, int b, void* scene);
    static int __cdecl CompareHitsByCameraDistance(const void* a, const void* b);
};

namespace Eclipse { class IGraphicsInternal {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual Graphics::ISceneInstance* GetCurrentScene();
}; }

extern Eclipse::IGraphicsInternal* g_graphics;

class Input {
public:
    static Input* Get();
    int* AxisPair(int* out, int* key);
};

struct CClientExoApp {
    char pad0[0x10c];
    World* world;
};

extern CClientExoApp* g_clientExoApp;
struct PickScratch {
    int pad0[2];
    union { int axis; unsigned hitId; };
    World* world;
    Math::Vector4f vA;
    int pad20[2];
    int out[2];
    Math::Vector4f vB;
    Math::Vector4f vD;  // also read as the Vector3 displacement
    __declspec(align(16)) Vector3 dir;
    World::HitResult hits[32];
    __forceinline PickScratch() : world(g_clientExoApp->world) {}
};

namespace SmartData {
    class Attribute {
    public:
        int Get();
    };
}

class CCCreature { public: int unk0; SmartData::Attribute objectId; };


class GameModePartyPicker {
public:
    struct StageEntry {
        unsigned creature;
        CCCreature* clone;
        char pad8[0x34 - 8];
    };
    virtual void vf0();
    char pad0[0x84 - 4];
    Graphics::ISceneInstance* stageScene;
    int unk88;
    StageEntry* entriesBegin;
    StageEntry* entriesEnd;
    __forceinline unsigned EntryCount() const { StageEntry* b = *(StageEntry* volatile*)&entriesBegin; return b ? entriesEnd-b : 0; }
    __forceinline StageEntry& Entry(unsigned i) { if (i < EntryCount()) return entriesBegin[i]; return ECBase::ECDynArray<StageEntry>::s_default; }
    StageEntry* PickEntryUnderCursor();

};

extern "C" void qsort(void* base, size_t n, size_t size, int (__cdecl* cmp)(const void*, const void*));



union PackedValue { __m128d doubles; __m128 floats; };
static __forceinline __m128 DifferenceOfPackedPoints(__m128d end, __m128d origin)
{
    PackedValue a, b;
    a.doubles = origin;
    b.doubles = end;
    return _mm_sub_ps(b.floats, a.floats);
}
// FUNCTION: 0x007675B0
GameModePartyPicker::StageEntry* GameModePartyPicker::PickEntryUnderCursor()
{
    PickScratch query;
    Math::Vector4f& vA = query.vA;
    Math::Vector4f& vB = query.vB;
    Math::Vector4f& vD = query.vD;
    Vector3& dir = query.dir;
    int* out = query.out;
    World::HitResult* hits = query.hits;
    query.axis = 0x2b;
    Input::Get()->AxisPair(out, &query.axis);
    Graphics::ICamera* q = static_cast<Graphics::ICamera*>(g_graphics->GetCurrentScene()->GetCamera());
    if (out[0] <= -1)
        return 0;
    if (out[1] <= -1)
        return 0;
    if (q == 0)
        return 0;
    vA.x = 0.0f;
    vA.y = 0.0f;
    vA.z = 0.0f;

    vB.x = 0.0f;
    vB.y = 0.0f;
    vB.z = 0.0f;

    q->UnprojectScreenPoint(out[0], out[1], &vA, &vB);
    PackedValue origin, end;
    origin.floats = _mm_load_ps(&vA.x);
    end.floats = _mm_load_ps(&vB.x);
    vD.v = DifferenceOfPackedPoints(end.doubles, origin.doubles);
    Vector3::Normalized(&dir, (const Vector3*)&query.vD);
    void* scene = stageScene->GetPhysicsScene(0);
    World* w = query.world;
    int n = w->Raycast(hits, 0x20, &vA, &dir, 2, 1, scene);
    if (n <= 0)
        return 0;
    qsort(hits, n, 0x30, &World::CompareHitsByCameraDistance);
    static unsigned s_preferredHitId = -1;
    int preferredIndex = -1;
    int i = 0;
    unsigned& hitId = query.hitId;
    hitId = 0xffffffff;
    while (i < n) {
        World::HitResult& hit = hits[i];
        if (hit.type != 2 || (hit.flags & 0x20000) == 0) {
            hitId = hit.id;
            break;
        }
        if (preferredIndex == -1 || hit.id == s_preferredHitId)
            preferredIndex = i;
        i = i + 1;
    }
    if (preferredIndex != -1) {
        if (hitId == 0xffffffff)
            hitId = hits[preferredIndex].id;
    }
    if (hitId == 0xffffffff)
        return 0;
    for (unsigned i = 0; i < EntryCount(); ++i) {
        StageEntry& e = Entry(i);
        if (e.clone->objectId.Get() == hitId)
            return &Entry(i);
    }
    return 0;
}
