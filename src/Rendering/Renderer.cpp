#include "Multithreading/Mutex.h"
#include "Graphics/RenderTarget.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBTextureResource.h"
#include "Renderer/FBRenderTargetResource.h"

template<class T> class FixedArray;

template<> class FixedArray<Graphics::RenderTarget*> {
public:
    static Graphics::RenderTarget* s_default;
};

extern Multithreading::Mutex g_renderTargetMutex;

extern int DAT_00c1e8d4;

namespace Renderer {
extern Graphics::RenderTarget** s_boundTargets;
}


namespace Renderer {
void ReleaseRenderTargets(unsigned char release);
}


__forceinline Graphics::RenderTarget** BoundSlot(unsigned i)
{
    if (!(i < (unsigned)DAT_00c1e8d4)) {
        return &FixedArray<Graphics::RenderTarget*>::s_default;
    }
    return &Renderer::s_boundTargets[i];
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* begin;
    T* end;
    static T s_default;
};
}


extern ECBase::ECDynArray<ECBase::ECString> DAT_00C1EB0C;

namespace Renderer {
bool IsFBEffectFileLoaded(ECBase::ECString* name);
}


namespace Renderer {
void* __cdecl CreateFrameBufferResource(const wchar_t* name, int kind);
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


extern unsigned int g_multisampleRequest;

extern unsigned int g_multisampleLimit;

// FUNCTION: 0x00455EC0
void __cdecl Renderer::ReleaseRenderTargets(unsigned char release)
{
    g_renderTargetMutex.Lock(-1);
    unsigned i = 0;
    do {
        if (*BoundSlot(i) != 0 && release != 0) {
            (*BoundSlot(i))->MarkUnbound();
        }
        Graphics::RenderTarget** p = BoundSlot(i);
        i = i + 1;
        *p = 0;
    } while (i < 5);
    g_renderTargetMutex.Unlock();
}

// FUNCTION: 0x00456280
bool Renderer::IsFBEffectFileLoaded(ECBase::ECString* name)
{
    unsigned i = 0;
    bool found = false;
    int count = DAT_00C1EB0C.begin == 0 ? 0 : (DAT_00C1EB0C.end - DAT_00C1EB0C.begin);
    while (!found) {
        ECBase::ECString* begin = DAT_00C1EB0C.begin;
        ECBase::ECString* end = DAT_00C1EB0C.end;
        if (i >= (unsigned)count) break;
        ECBase::ECString* other;
        if (begin == 0 || i >= (unsigned)(end - begin))
            other = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        else
            other = begin + i;
        if (name->EqualsNoCase(other))
            found = true;
        ++i;
    }
    return found;
}

namespace Renderer {
// FUNCTION: 0x0045AFE0
unsigned int GetMinOfLimits(void)
{
    unsigned int a = g_multisampleLimit;
    unsigned int b = g_multisampleRequest;
    if (a < b)
        return a;
    return b;
}
}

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

// FUNCTION: 0x004622F0
void* Renderer::VectorAtOrEmpty::AtOrEmpty(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
