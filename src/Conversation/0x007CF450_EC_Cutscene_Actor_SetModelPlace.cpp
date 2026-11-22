#include <windows.h>
#include <xmmintrin.h>
// World.h carries a partial Vector3 declaration used only for UnitY.
#define Vector3 PathfindingUnitYDeclaration
#include "Pathfinding/World.h"
#undef Vector3

class Vector3 {
public:
    static bool NotEquals(const Vector3* a, const Vector3* b);
    float x, y, z;
};

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x, y, z, w;
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCArea {
public:
    int pad0;
    SmartData::Attribute attr;
};

class CutscenePlayer {
public:
    CCArea* area;
    char pad0[0x28 - 4];
    bool lightOcclusion;
};

class CAppearance {
public:
    char pad0[0x64];
    float height;
};

class AnimBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual unsigned char SetFlaggedMeshValue(int v);
    bool SetPosition(Math::Vector4f* position);
};

namespace EC { namespace Cutscene {
class Entity {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual AnimBase* GetEntityFromSlot60();
};
} }

class CCCreature {
public:
    char pad0[0x70];
    EC::Cutscene::Entity sub70;
    char pad74[0x7b0 - 0x74];
    CAppearance* appearance;
    void SetLightSubsetIndex(int index);
};

namespace Graphics {
class IBaseObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void SetPlaceXYZ(Math::Vector4f* position);
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vfunction12(int cell);
};
}

class CClientExoApp {
public:
    char pad0[0x118];
    Pathfinding::World* pathfindingWorld;
};

extern CClientExoApp* g_clientExoApp;

class SoundEmitter {
public:
    char pad0[0x1d];
    unsigned char dirty;
    char pad1[0x30 - 0x1e];
    Math::Vector4f position;
    char pad2[0x60 - 0x40];
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetModelPlace(Math::Vector4f* position, unsigned char storeBase);
    static __forceinline void SetModelPlaceImpl(Math::Vector4f* position, Actor* self, unsigned char storeBase);
    void* GetMappedCreature();

    char pad0[0x90];
    Math::Vector4f basePosition;
    char pad1[0xb0 - 0xa0];
    Math::Vector4f position;
    char pad2[0x150 - 0xc0];
    CutscenePlayer* player;
    Graphics::IBaseObject* model;
    char pad3[0x1c0 - 0x158];
    unsigned int mappedCreatureId;
    char pad4[0x1e0 - 0x1c4];
    AnimBase* assembledEntity;
    char pad5[0x3f0 - 0x1e4];
    SoundEmitter soundEmitter;
    char pad6[0x514 - 0x450];
    int lightSubsetCell;
};
}
}

__forceinline void EC::Cutscene::Actor::SetModelPlaceImpl(Math::Vector4f* arg, Actor* self, unsigned char storeBase)
{
    Math::Vector4f v;
    float* __restrict pos = (float*)arg;
    float local_54 = 0.0f;
    CClientExoApp* app = g_clientExoApp;
    CutscenePlayer* pl = self->player;
    CCArea* area = pl ? pl->area : 0;
    bool bVar6 = pl->lightOcclusion;
    bool bVar8 = false;
    int cell = -1;
    if (bVar6 && app && area) {
        struct { Math::Vector4f pos; float x, y, z, w; int area; } loc;
        loc.x = 0.0; loc.y = 0.0; loc.z = 0.0;
        loc.area = (int)area->attr.Get();
        Pathfinding::World* w = app->pathfindingWorld;
        *(__m128*)&loc.pos = *(__m128*)pos;
        if (w && w->GetCellData(&loc, 0, &cell)) {
            bVar8 = cell != self->lightSubsetCell;
        }
    }
    if (self->mappedCreatureId != 0xffffffff) {
        if (app) {
            CCCreature* c = (CCCreature*)self->GetMappedCreature();
            if (c) {
                AnimBase* anim = c->sub70.GetEntityFromSlot60();
                anim->SetPosition((Math::Vector4f*)pos);
                if (bVar6) {
                    c->SetLightSubsetIndex(cell);
                }
                CAppearance* ap = c->appearance;
                local_54 = 0.9f;
                if (ap) {
                    local_54 = ap->height * 0.5;
                }
            }
        }
    } else {
        if (self->model != 0) {
            self->model->SetPlaceXYZ((Math::Vector4f*)pos);
            if (bVar6 && bVar8) {
                self->model->vfunction12(cell);
                self->lightSubsetCell = cell;
            }
        } else if (self->assembledEntity != 0) {
            self->assembledEntity->SetPosition((Math::Vector4f*)pos);
            if (bVar6 && bVar8 && self->assembledEntity->SetFlaggedMeshValue(cell))
                self->lightSubsetCell = cell;
        }
    }
LAB_end:
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2] + local_54;
    if (Vector3::NotEquals((const Vector3*)&self->soundEmitter.position, (const Vector3*)&v)) {
        *(__m128*)&self->soundEmitter.position = *(__m128*)&v;
        self->soundEmitter.dirty = 1;
    }
    if (storeBase != 0) {
        *(__m128*)&self->basePosition = *(__m128*)pos;
    }
    *(__m128*)&self->position = *(__m128*)pos;
}

// FUNCTION: 0x007CF450
void EC::Cutscene::Actor::SetModelPlace(Math::Vector4f* arg, unsigned char storeBase)
{
    SetModelPlaceImpl(arg, this, storeBase);
}
