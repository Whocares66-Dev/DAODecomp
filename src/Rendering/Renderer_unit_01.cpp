#include "Renderer/FrameBufferEffect.h"
#include <xutility>
#include <windows.h>
#undef FindResource
#include "Graphics/GraphicsDriver.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <wchar.h>
#include <new>
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FrameBufferInstruction.h"
#define FBICopyBackbufferToTarget(target) FBICopyBackbufferToTarget(target) throw()
#include "Renderer/FBICopyBackbufferToTarget.h"
#undef FBICopyBackbufferToTarget
#define FBICopyTargetToTarget(...) FBICopyTargetToTarget(__VA_ARGS__) throw()
#include "Renderer/FBICopyTargetToTarget.h"
#undef FBICopyTargetToTarget
#include "Renderer/FBBackbufferResource.h"
namespace Graphics
{
void *__cdecl GetCurrentDriver();
} // namespace Graphics
namespace Renderer
{
void *__cdecl GetPreallocatedResource(int);
static __forceinline FrameBufferResource *ResolveTarget(FrameBufferResource *r)
{
    switch (r->kind)
    {
    case 0:
        return r;
    case 1: {
        register int index = ((FBBackbufferResource *)r)->sizeClass;
        return (FrameBufferResource *)GetPreallocatedResource(index);
    }
    default:
        return 0;
    }
}
bool __cdecl FBParseCopy(FrameBufferFilter *, FrameBufferEffect *);
} // namespace Renderer
// From src/Rendering/0x00460A40_Renderer_FBParseCopy.cpp
// FUNCTION: 0x00460A40
bool __cdecl Renderer::FBParseCopy(FrameBufferFilter *filter, FrameBufferEffect *effect)
{
    FrameBufferFilter *f = (FrameBufferFilter *)filter;
    FrameBufferEffect *e = (FrameBufferEffect *)effect;
    ECBase::ECString source(wcstok(0, L" \t"));
    int mode = 5;
    wchar_t *token = wcstok(0, L" \t");
    while (_wcsicmp(token, L"to") == 0)
    {
        token = wcstok(0, L" \t");
        if (!token)
            return false;
    }
    ECBase::ECString dest(token);
    int state = 0;
    token = wcstok(0, L" \t");
    while (token && state != 2)
    {
        switch (state)
        {
        case 0:
            state = _wcsicmp(token, L"filter") ? 2 : 1;
            break;
        case 1:
            if (!_wcsicmp(token, L"point"))
                mode = 6;
            else if (!_wcsicmp(token, L"linear"))
                mode = 7;
            state = 2;
            break;
        }
        token = wcstok(0, L" \t");
    }
    register FrameBufferInstruction *instruction;
    if (source.EqualsNoCase(L"backbuffer"))
    {
        FrameBufferResource *dst = e->FindResource(&dest);
        if (!dst)
            return false;
        if (dst->kind != 0 && dst->kind != 1)
            return false;
        ResolveTarget(dst);
        static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver())->GetDisplaySettings();
        FBICopyBackbufferToTarget *created = new FBICopyBackbufferToTarget(dst);
        instruction = reinterpret_cast<FrameBufferInstruction *>(created);
    }
    else
    {
        FrameBufferResource *src = e->FindResource(&source);
        if (!src)
            return false;
        FrameBufferResource *dst = e->FindResource(&dest);
        if (!dst)
            return false;
        int srcKind = src->kind;
        int dstKind = dst->kind;
        if (srcKind != 0 || dstKind != 0)
            return false;
        FBICopyTargetToTarget *created =
            new FBICopyTargetToTarget((RenderTargetObj *)src, (RenderTargetObj *)dst, mode);
        instruction = reinterpret_cast<FrameBufferInstruction *>(created);
    }
    _ReadWriteBarrier();
    if (instruction)
    {
        if (instruction->enabled)
        {
            f->AddInstruction(instruction);
            return true;
        }
        delete instruction;
    }
    return false;
}

#include "Renderer/FrameBufferEffect.h"
#include <wchar.h>
#include <stdlib.h>
#include <ctype.h>
#include "ECBase/ECString.h"
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBIAssignEclipseParameter.h"
#include "Renderer/FBIAssignVector4fFromResource.h"
#include "Renderer/FBIAssignFloat32FromResource.h"
#include "Renderer/FBIAssignFloat32.h"
// the exe sets no cleanup state around this new: its constructor (0x0045D3C0)
// cannot throw (open: was its body visible here, in the original unit?)
#define FBIAssignFloat32ToResource(resource, value) FBIAssignFloat32ToResource(resource, value) throw()
#include "Renderer/FBIAssignFloat32ToResource.h"
#undef FBIAssignFloat32ToResource
#undef FindResource
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/IFBGenericSurfaceResource.h"

namespace Renderer
{
void *__cdecl GetPreallocatedResource(int);
bool __cdecl BindTargetToFilter(void *, void *, wchar_t *);

#pragma strict_gs_check(on)
// From src/Rendering/0x00460590_Renderer_FBParseAssignment.cpp
// FUNCTION: 0x00460590
bool __cdecl FBParseAssignment(wchar_t *lhs, FrameBufferFilter *filter, FrameBufferEffect *effect)
{
    ECBase::ECString name(lhs);
    FBFloat32Resource *resource = (Renderer::FBFloat32Resource *)(effect->FindResource(&name));
    wchar_t *token = wcstok(0, L" \t");
    while (!_wcsicmp(token, L"="))
    {
        token = wcstok(0, L" \t");
        if (!token)
            return false;
    }
    if (resource)
    {
        if (!isdigit(*token))
            return false;
        FrameBufferInstruction *ins = (FrameBufferInstruction *)new FBIAssignFloat32ToResource(
            (FBFloat32Resource *)resource, (float)_wtof(token));
        if (ins->enabled)
        {
            filter->AddInstruction(ins);
            return true;
        }
        delete ins;
        return false;
    }
    name.Assign(token);
    resource = (Renderer::FBFloat32Resource *)(effect->FindResource(&name));
    if (resource)
    {
        FrameBufferInstruction *ins = 0;
        switch (resource->kind)
        {
        case 3:
            ins = (FrameBufferInstruction *)new FBIAssignFloat32FromResource(resource, filter, lhs);
            break;
        case 4:
            ins = (FrameBufferInstruction *)new FBIAssignVector4fFromResource(resource, filter, lhs);
            break;
        case 5:
            ins = (FrameBufferInstruction *)new FBIAssignEclipseParameter((EclipseSource *)resource, filter, lhs);
            break;
        case 0:
            return BindTargetToFilter(filter, resource, lhs);
        case 1: {
            int index = static_cast<FBBackbufferResource *>(static_cast<FrameBufferResource *>(resource))->sizeClass;
            return BindTargetToFilter(filter, GetPreallocatedResource(index), lhs);
        }
        default:
            return false;
        }
        if (ins)
        {
            if (ins->enabled)
            {
                filter->AddInstruction(ins);
                return true;
            }
            delete ins;
        }
        return false;
    }
    if (isdigit(*token))
    {
        FrameBufferInstruction *ins = (FrameBufferInstruction *)new FBIAssignFloat32(filter, lhs, (float)_wtof(token));
        if (ins->enabled)
        {
            filter->AddInstruction(ins);
            return true;
        }
        delete ins;
        return false;
    }
    unsigned pos = name.find(L'.', 0);
    if (!pos)
        return false;
    ECBase::ECString base = name.CheckedSubstring(0u, pos);
    ECBase::ECString field = name.CheckedSubstring(pos + 1, name.size() - pos - 1);
    resource = (Renderer::FBFloat32Resource *)(effect->FindResource(&base));
    if (!resource || (resource->kind != 0 && resource->kind != 1))
        return false;
    FBFloat32Resource *target = 0;
    switch (resource->kind)
    {
    case 0:
        target = resource;
        break;
    case 1: {
        int index = static_cast<FBBackbufferResource *>(static_cast<FrameBufferResource *>(resource))->sizeClass;
        target = (FBFloat32Resource *)GetPreallocatedResource(index);
        break;
    }
    }
    FrameBufferInstruction *ins;
    if (!_wcsicmp(field.c_str(), L"width"))
        ins = new FBIAssignFloat32(filter, lhs,
                                   static_cast<float>(static_cast<unsigned int>(
                                       reinterpret_cast<IFBGenericSurfaceResource *>(target)->width)));
    else if (!_wcsicmp(field.c_str(), L"height"))
        ins = new FBIAssignFloat32(filter, lhs,
                                   static_cast<float>(static_cast<unsigned int>(
                                       reinterpret_cast<IFBGenericSurfaceResource *>(target)->height)));
    else
        return false;
    if (ins && ins->enabled)
    {
        filter->AddInstruction(ins);
        return true;
    }
    return false;
}
} // namespace Renderer
#pragma strict_gs_check(off)

// Isolate legacy dependency declarations supplied by the consolidated headers.
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FBEffectRequest.h"

template <> __declspec(noalias) int ECBase::ECDynArray<unsigned int>::IndexOf(const unsigned int &);

template <class T> static __forceinline void AddUnique(ECBase::ECDynArray<T> *entries, const T &value)
{
    if (entries->IndexOf(value) == -1)
        entries->push_back(value);
}

namespace Renderer
{
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name);
}

namespace Renderer
{
// From src/Rendering/0x00457430_Renderer_MergeLoadedFBEffects.cpp
// FUNCTION: 0x00457430
void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, ECBase::ECDynArray<FrameBufferEffect *> *effects)
{
    unsigned i = 0;
    struct
    {
        unsigned char pad0, pad1, pad2;
        bool handled;
        unsigned count;
        unsigned dependency;
    } loop;

    loop.handled = request->owner == 0;
    loop.count = effects->size();
    _ReadWriteBarrier();
    while (i < loop.count)
    {
        FrameBufferEffect *effect = *effects->GetOrDefault(i);
        FrameBufferEffect *loaded = FindFrameBufferEffect(&effect->name);
        if (loaded)
        {
            if (loaded != effect)
            {
                delete effect;
                *effects->GetOrDefault(i) = loaded;
                effect = loaded;
            }
        }
        else
        {
            g_loadedFrameBufferEffects.Add(effect, 0);
        }

        if (!loop.handled && request->effect.EqualsNoCase(&effect->name))
        {
            loop.handled = true;
            FrameBufferEffect *owner = reinterpret_cast<FrameBufferEffect *>(request->owner);
            loop.dependency = reinterpret_cast<unsigned>(effect);
            AddUnique(reinterpret_cast<ECBase::ECDynArray<unsigned> *>(&owner->requirements), loop.dependency);
            loop.dependency = static_cast<unsigned>(request->owner);
            AddUnique(reinterpret_cast<ECBase::ECDynArray<unsigned> *>(&effect->dependents), loop.dependency);
        }
        ++i;
    }

    if (loop.count == 0)
        return;
    g_loadedFrameBufferEffects.Sort();
}
} // namespace Renderer

#include "Renderer/FBIBindBackBuffer.h"
#include "Renderer/FBIBindTarget.h"

extern void *g_pendingFBBind;

namespace Renderer
{
// FUNCTION: 0x00460CE0
bool __cdecl FBParseBind(FrameBufferFilter *filter, FrameBufferEffect *effect)
{
    enum ParseState
    {
        ReadTarget,
        AfterTarget,
        ReadSlot,
        AfterSlot,
        CheckViewport = 5,
        AfterViewportKeyword,
        ReadViewportMode,
        Finished
    };
    enum SpecialTarget
    {
        NoSpecialTarget,
        BackBuffer,
        NullTarget
    };
    enum ViewportMode
    {
        Original,
        Recalculate,
        Stored
    };

    FrameBufferResource *resource = 0;
    wchar_t *token = wcstok(0, L" \t");
    int slot = 0;
    ParseState state = ReadTarget;
    SpecialTarget special = NoSpecialTarget;
    ViewportMode viewport = Original;
    while (token && state != Finished)
    {
        switch (state)
        {
        case ReadTarget: {
            ECBase::ECString name(token);
            resource = effect->FindResource(&name);
            if (resource && resource->kind != 0 && resource->kind != 1)
                return false;
            if (resource && resource->kind == 1)
            {
                slot = static_cast<FBBackbufferResource *>(resource)->sizeClass;
                state = AfterSlot;
            }
            else
            {
                if (!resource)
                {
                    if (_wcsicmp(token, L"at") == 0)
                        state = ReadSlot;
                    else if (_wcsicmp(token, L"viewport") == 0)
                        state = AfterViewportKeyword;
                    else if (_wcsicmp(token, L"backbuffer") == 0)
                        special = BackBuffer;
                    else if (_wcsicmp(token, L"null") == 0)
                        special = NullTarget;
                    break;
                }
                state = AfterTarget;
            }
            break;
        }
        case AfterTarget:
            if (_wcsicmp(token, L"at") == 0)
                state = ReadSlot;
            else if (_wcsicmp(token, L"viewport") == 0)
                state = AfterViewportKeyword;
            break;
        case ReadSlot:
            isdigit(*token);
            slot = _wtoi(token);
            state = AfterSlot;
            break;
        case AfterSlot:
            if (_wcsicmp(token, L"viewport") == 0)
            {
                state = ReadViewportMode;
                break;
            }
            // A nonmatching token falls through to the second viewport check.
        case CheckViewport:
        case AfterViewportKeyword:
            if (_wcsicmp(token, L"viewport") == 0)
                state = ReadViewportMode;
            break;
        case ReadViewportMode:
            if (_wcsicmp(token, L"original") == 0)
                viewport = Original;
            else if (_wcsicmp(token, L"recalculate") == 0)
                viewport = Recalculate;
            else if (_wcsicmp(token, L"stored") == 0)
                viewport = Stored;
            state = Finished;
            break;
        }
        token = wcstok(0, L" \t");
    }

    FrameBufferInstruction *instruction = 0;
    if (resource)
    {
        if (resource->kind == 1)
        {
            RenderTarget *target = static_cast<RenderTarget *>(GetPreallocatedResource(slot));
            instruction = new FBIBindTarget(target, slot, viewport);
            g_pendingFBBind = target;
        }
        else
        {
            instruction = new FBIBindTarget(reinterpret_cast<RenderTarget *>(resource), slot, viewport);
            g_pendingFBBind = resource;
        }
    }
    else
    {
        switch (special)
        {
        case BackBuffer:
            instruction = new FBIBindBackBuffer(viewport);
            g_pendingFBBind = 0;
            break;
        case NullTarget:
            instruction = new FBIBindTarget(0, slot, Original);
            g_pendingFBBind = 0;
            break;
        }
    }
    if (instruction)
    {
        if (instruction->enabled)
        {
            filter->AddInstruction(instruction);
            return true;
        }
        delete instruction;
    }
    return false;
}
} // namespace Renderer
