#include "Renderer/FrameBufferFilter.h"  // verified class header (tools/adopt.py)
#include "Renderer/FBIRunSemantic.h"  // verified class header (tools/adopt.py)
#include "VC8StringOperations.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBTextureResource.h"
#include "Renderer/FBRenderTargetResource.h"
#include <vector>

extern "C" wchar_t* __cdecl wcstok(wchar_t* string, const wchar_t* delimiters);
extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

extern void* g_pendingFBBind;

namespace Renderer {




class FrameBufferEffect {
public:
    static bool ParseRunInstruction(FrameBufferFilter* effect, unsigned short* unused) throw();
};

}

namespace Renderer {
void* __cdecl CreateFrameBufferResource(const wchar_t* name, int kind);
}

namespace Renderer {
class LightList {
public:
    int pad0[0x184 / 4];
    float unk184;
    int pad1[(0x194 - 0x188) / 4];
    unsigned char unk194;
    unsigned char pad2[2];
    unsigned char unk197;
    static bool LightBefore(void* a, void* b);
};
}

namespace General {
class ObjectNodeLightReferenceSafePointer {
public:
    void* target;
    int unk4;
};
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Renderer {
class VectorAtOrEmpty {
public:
    int unk0;
    int first;
    int last;
    static General::ObjectNodeLightReferenceSafePointer s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)((last - first) >> 3); }
    General::ObjectNodeLightReferenceSafePointer& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(General::ObjectNodeLightReferenceSafePointer*)(first + pos * 8);
    }
    void* AtOrEmpty(unsigned int index);
};
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);


extern void* DAT_00C1EF24;

static inline void*& NullSlot() { return DAT_00C1EF24; }

namespace Renderer {
class LightGroup {
public:
    void* SlotAt(unsigned int index);
    std::vector<void*> indices;
};
}

// From src/Rendering/0x004610A0_Renderer_FrameBufferEffect_ParseRunInstruction.cpp
// FUNCTION: 0x004610A0
bool Renderer::FrameBufferEffect::ParseRunInstruction(FrameBufferFilter* effect, unsigned short* unused) throw() {
    FBIRunSemantic* instruction;
    wchar_t* token = wcstok(0, L" \t");
    if (token == 0 || _wcsicmp(token, L"preferred") == 0) {
        void* target = effect->FindSemantic(0);
        if (target == 0) {
            return false;
        }
        instruction = new FBIRunSemantic(effect, target, g_pendingFBBind);
    } else {
        if (_wcsicmp(token, L"semantic") != 0) {
            return false;
        }
        wchar_t* name = wcstok(0, L" \t");
        if (name == 0) {
            return false;
        }
        void* target = effect->FindSemantic(name);
        if (target == 0) {
            return false;
        }
        instruction = new FBIRunSemantic(effect, target, g_pendingFBBind);
    }
    g_pendingFBBind = 0;
    if (instruction != 0) {
        if (instruction->unk4 != 0) {
            effect->AddInstruction(instruction);
            return true;
        }
        delete instruction;
    }
    return false;
}

// From src/Rendering/0x00461990_Renderer_CreateFrameBufferResource.cpp
// FUNCTION: 0x00461990
void* __cdecl Renderer::CreateFrameBufferResource(const wchar_t* name, int kind)
{
    void* pvVar2 = 0;
    if (name != 0) {
        ECBase::ECString s(name);
        switch (kind) {
        case 0: {
            FBRenderTargetResource* r = new FBRenderTargetResource(s);
            pvVar2 = r;
            break;
        }
        case 2: {
            FBTextureResource* r = new FBTextureResource(s);
            pvVar2 = r;
            break;
        }
        case 3: {
            FBFloat32Resource* r = new FBFloat32Resource(s);
            pvVar2 = r;
            break;
        }
        case 4: {
            FBVector4fResource* r = new FBVector4fResource(s);
            pvVar2 = r;
            break;
        }
        case 5: {
            FBEclipseResource* r = new FBEclipseResource(s);
            pvVar2 = r;
            break;
        }
        case 1: {
            FBBackbufferResource* r = new FBBackbufferResource(s, 1);
            pvVar2 = r;
            break;
        }
        }
    }
    return pvVar2;
}

// From src/Rendering/0x00461EB0_Renderer_LightList_LightBefore.cpp
// FUNCTION: 0x00461EB0
bool __cdecl Renderer::LightList::LightBefore(void* a, void* b) {
    Renderer::LightList* pa = (Renderer::LightList*)a;
    Renderer::LightList* pb = (Renderer::LightList*)b;
    if (pa->unk194 == 1 && pb->unk194 == 0) {
        return true;
    }
    if (pa->unk194 != 0 || pb->unk194 != 1) {
        if (pa->unk197 < pb->unk197) {
            return true;
        }
        if (pa->unk197 <= pb->unk197 && pa->unk184 > pb->unk184) {
            return true;
        }
    }
    return false;
}

// From src/Rendering/0x004622F0_Renderer_VectorAtOrEmpty.cpp
// FUNCTION: 0x004622F0
void* Renderer::VectorAtOrEmpty::AtOrEmpty(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}

// From src/Rendering/0x00462320_Renderer_LightGroup_SlotAt.cpp
// FUNCTION: 0x00462320
void* Renderer::LightGroup::SlotAt(unsigned int index)
{
    void** p;
    if (index < indices.size())
        p = &indices[index];
    else
        p = &NullSlot();
    return *p;
}
