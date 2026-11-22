#pragma once
#include <xmmintrin.h>
#include <math.h>
#include "Graphics/MaterialStateOverride.h"
#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"
#include "FloatRamp.h"
#include <new>
namespace PtrVector_AtOrDefault { extern void* s_default; }
namespace std {
template<> class vector<unsigned int> {
public:
    int unk0; unsigned* first; unsigned* last;
    unsigned size() const;
    void push_back(const unsigned& v);
    __forceinline unsigned InlineSize() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline unsigned& Checked(unsigned i) const { if (!(i < InlineSize())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline unsigned* At(unsigned i) const { if (i < InlineSize()) return &Checked(i); return (unsigned*)&PtrVector_AtOrDefault::s_default; }
};
}
namespace Multithreading { class Event { public: Event(unsigned char, unsigned char); ~Event(); bool Wait(unsigned int); char pad[16]; }; }
namespace Math { class SineFade { public: void Advance(float); }; }
namespace EC {
class CExteriorChunk { public: void ReleaseDetailRef(int); void AddDetailRef(int); bool LoadDetailRim(int, bool); };
class DetailModel {
public:
    virtual void vslot0(int flags);
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual bool vslot17(void* scene);
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37(void* ref);
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual unsigned int vslot41();
};
class ModelPlacement { public: ModelPlacement(); ~ModelPlacement(); static void* __cdecl CreateObject(void*); int pad0[0x2c]; int pad1[5]; int flagC4; int pad2[30]; };
class Job { public: virtual void Release(int); int unk4[5]; Job* child; };
class TileFade { public: TileFade(); ~TileFade() throw(); float Begin(); void End(); unsigned char active; char pad[3]; };
struct SineFade {
    float from, to, duration, current, saved, elapsed, fraction; unsigned char active; char pad[3];
    SineFade() { fraction = 0.0f; elapsed = 0.0f; duration = 0.0f; active = false; saved = 0.0f; }
};
union __declspec(align(16)) V4 { struct { float x, y, z, w; }; __m128 m; };
struct BoundsSphere { union { struct { float x,y,z,w; }; __m128 m; }; BoundsSphere() : x(0.0f), y(0.0f), z(0.0f) {} };
class ChunkTile {
public:
    ModelPlacement records[2];
    union { DetailModel* detail[2]; unsigned int slots[2]; struct { void* unk280; void* unk284; }; };
    CExteriorChunk* unk288; int pad1;
    BoundsSphere boundsSphere;
    float unk2A0; union { float unk2A4; float radiusSq; }; float unk2A8, unk2AC, unk2B0, unk2B4;
    int unk2B8, unk2BC;
    TileFade fade; SineFade sine;
    float distSq; bool unk2E8; char pad2E9[3];
    union { GraphicsStructures::ConstructLightmapForExistingModelTask* task; Job* unk2EC; };
    Multithreading::Event waitEvent;
    void SetBounds(const void*, float);
    static void __cdecl ReplaceModelResource(void*, void*);
    void RemoveOtherDetailModels(void*);
    void SetModelOpacity(void*, float, bool);
    void PlaceModel(DetailModel*, void*, bool);
    void SetDetail(int, void*, bool);
    void DropToCoarseDetail(void*);
    void ChooseDetail(void*, void*);
    void Update(float, void*, void*);
    ~ChunkTile();
    void CollectModels(void*);
    ChunkTile(void*);
};
}
