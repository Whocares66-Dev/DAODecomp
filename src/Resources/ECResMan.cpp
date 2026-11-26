#include "ECBase/ECString.h"
#include <windows.h>
#include "Graphics/ISceneInstance.h" // verified class header (tools/adopt.py)

namespace ECResMan
{
bool __cdecl IsValidResourceName(const ECBase::ECString& name, bool strictSingleDot);
}

namespace ECResMan
{
ECBase::ECString GetFileExtension(ECBase::ECString* path);
}

extern ECBase::ECString g_emptyString;

// best attempt, score 41 (0 = match), GPT-6.1 Terra (Codex): Best score 41, 581 bytes, no reference problems;
// differences at +0xb2-0xd4 initialization and color stack offset, +0xec-0x109 selection registers, +0x11d comparison
// direction, +0x14c-0x163 and +0x1e3 color offset. Grouped vector and temporary locals to match frame and calls,
// pointer selection improved score from 333 to 41; alignment and declaration-order variants failed to fix color
// allocation. Suspect padded or naturally aligned color type and source-level accessor shape.

namespace GraphicsStructures
{
class GraphicsStructuresManager
{
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual Graphics::IBaseObject* vf08(
        void* a, void* b, int c, int d, int e, const ECBase::ECString* f, const ECBase::ECString* g);
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24(Graphics::IBaseObject* o);
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual bool FillIds(void* resource, ECBase::ECDynArray<GraphicsStructures::Object*>* ids);
};
}

namespace Graphics
{
class IGraphics
{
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
    virtual ISceneInstance* GetScene();
};
}

extern Graphics::IGraphics* g_graphics;
extern ECBase::ECString g_emptyString;

namespace ECResMan
{
unsigned char __stdcall ReloadModelInstances(void* resource);
}

// The scene header omits the out-of-line string constructor and assignment.
struct NameStorage {
    __declspec(align(4)) char bytes[sizeof(ECBase::ECString)];
    void FUN_004C0D90();
    ECBase::ECString& FUN_004C2AB0(const ECBase::ECString&);
    __forceinline ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(bytes); }
    __forceinline NameStorage() { FUN_004C0D90(); }
    __forceinline ~NameStorage() { get().~ECString(); }
};

typedef Graphics::IBaseObject Model;
// IBaseObject has placeholder signatures for these four slots.
class ModelMethods
{
public:
    virtual void vf00();
    virtual void vf04();
    virtual const ECBase::ECString& GetName();
    virtual void vf0C();
    virtual void SetPosition(Math::Vector4f*);
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual Math::Vector4f* GetPosition(Math::Vector4f*);
    virtual Quaternion* GetOrientation(Quaternion*);
};

// From src/Resources/0x004C55F0_ECResMan_IsValidResourceName.cpp
// FUNCTION: 0x004C55F0
bool __cdecl ECResMan::IsValidResourceName(const ECBase::ECString& name, bool strictSingleDot)
{
    int length = name.GetLength();
    int lastDot = -1;
    if (length == 0 || length > 32)
        return false;

    for (int i = 0; i < length; ++i) {
        wchar_t c = name.CharAt(i);
        if (c == L'.') {
            if (lastDot > 0 && strictSingleDot == true)
                return false;
            lastDot = i;
        } else if ((c < L'a' || c > L'z') && (c < L'A' || c > L'Z') && (c < L'0' || c > L'9') && c != L'_' && c != L'-'
            && c != L'(' && c != L')' && c != L' ') {
            return false;
        }
    }
    if (lastDot >= 1 && length - lastDot <= 4)
        return true;
    return false;
}

// From src/Resources/0x004E6EE0_ECResMan_GetFileExtension.cpp
// FUNCTION: 0x004E6EE0
ECBase::ECString ECResMan::GetFileExtension(ECBase::ECString* path)
{
    int idx = path->rfind(L'.');
    if (idx != -1) {
        return path->CheckedSubstring(idx + 1, -1);
    }
    return g_emptyString;
}

// From src/Resources/0x00602B70_ECResMan_ReloadModelInstances.cpp
// FUNCTION: 0x00602B70
unsigned char __stdcall ECResMan::ReloadModelInstances(void* resource)
{
    struct Locals {
        int pad[3];
        Quaternion orientation;
        ECBase::ECDynArray<GraphicsStructures::Object*> ids;
        void* key;
        Math::Vector4f transform;
        Quaternion color;
        __forceinline Locals(void* p)
            : ids((key = p, 0))
        {
        }
    } ctx(resource);
    if (!GraphicsStructures::GraphicsStructuresManager::Get()->FillIds(resource, &ctx.ids)) {
        return 0;
    }
    Graphics::ISceneInstance* scene = g_graphics->GetScene();
    int count = ctx.ids.RawFirst() == 0 ? 0 : (ctx.ids.RawLast() - ctx.ids.RawFirst());
    Quaternion& col = ctx.orientation;
    col.x = 0.0f;
    col.y = 0.0f;
    col.z = 0.0f;
    col.w = 1.0f;
    Math::Vector4f pos;
    pos.w = 1.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    NameStorage name;
    for (int i = 0; i < count; ++i) {
        Model* obj;
        GraphicsStructures::Object** entry;
        GraphicsStructures::Object** first = ctx.ids.RawFirst();
        unsigned size = first ? ctx.ids.RawLast() - first : 0;
        if ((unsigned)i < size)
            entry = first + i;
        else
            entry = &ECBase::ECDynArray<GraphicsStructures::Object*>::s_default;
        obj = reinterpret_cast<Model*>(*entry);
        Math::Vector4f* r = reinterpret_cast<ModelMethods*>(obj)->GetPosition(&ctx.transform);
        if (&pos != r) {
            pos = *r;
        }
        Quaternion* c = reinterpret_cast<ModelMethods*>(obj)->GetOrientation(&ctx.color);
        col.x = c->x;
        col.y = c->y;
        col.z = c->z;
        col.w = c->w;
        name.FUN_004C2AB0(reinterpret_cast<ModelMethods*>(obj)->GetName());
        if (scene)
            scene->RemoveObject(obj, false);
        GraphicsStructures::GraphicsStructuresManager::Get()->vf24(obj);
        delete obj;
        Model* n = GraphicsStructures::GraphicsStructuresManager::Get()->vf08(
            ctx.key, &name.get(), -1, -1, 0, &g_emptyString, &g_emptyString);
        if (n) {
            reinterpret_cast<ModelMethods*>(n)->SetPosition(&pos);
            n->SetOrientation(&col);
            scene->AddObject(n, true);
        }
    }
    return 1;
}
