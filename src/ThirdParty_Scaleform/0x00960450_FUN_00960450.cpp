#include "GRefCountBase.h"
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <new>
#include <intrin.h>
#include "ResourceHandle.h"
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"

// These headers embed different declarations for identically named types.
namespace FontAPI {
#include "GFxFont.h"
}
namespace FontResourceAPI {
#include "GFxFontResource.h"
}

namespace GMemory { void* __stdcall Alloc(unsigned); }
struct FUN_0090BC40_Class { void FUN_0090BC40(GRefCountBaseImpl*); };
struct Owner { void FUN_0090BCE0(char*); };
struct State { int state; GFxResource* owner; };
struct FUN_0090BE50_Class { int FUN_0090BE50(State*, ResourceHandle*); };
struct FontProvider {
    virtual void vf00();
    virtual FontAPI::GFxFont* CreateFont(int, unsigned);
};

ResourceHandle* FUN_0095EBD0(ResourceHandle*, int, unsigned, FontProvider*);
GRefCountBaseImpl* __fastcall FUN_0090B860(int*);

// Resolves or creates a font resource for the supplied key.
// FUNCTION: 0x00960450
GRefCountBaseImpl* FUN_00960450(int a, unsigned b, FontProvider* source, FUN_0090BE50_Class* library) {
    FontResourceAPI::ResourceHandle handle;
    ResourceHandle* key = reinterpret_cast<ResourceHandle*>(&handle);
    FUN_0095EBD0(key, a, b, source);
    State value = {0, 0};
    GRefCountBaseImpl* result = 0;
    if (library->FUN_0090BE50(&value, key) == 3) {
        FontResourceAPI::GFxFont* font = reinterpret_cast<FontResourceAPI::GFxFont*>(source->CreateFont(a, b));
        if (font) {
            void* mem = GMemory::Alloc(sizeof(FontResourceAPI::GFxFontResource));
            if (mem) result = reinterpret_cast<GRefCountBaseImpl*>(new(mem) FontResourceAPI::GFxFontResource(font, &handle));
            else result = 0;
        }
        if (result) reinterpret_cast<FUN_0090BC40_Class*>(value.owner)->FUN_0090BC40(result);
        else reinterpret_cast<Owner*>(value.owner)->FUN_0090BCE0("");
        if (font) font->unk8->release(font, 0);
    } else result = FUN_0090B860(&value.state);
    if (value.state == 1) value.owner->Release();
    else if (value.state >= 2) static_cast<FontResourceAPI::RefOps*>(value.owner->unk8)->release(value.owner, 0);
    if (handle.ops) handle.ops->Release(handle.value);
    return result;
}
