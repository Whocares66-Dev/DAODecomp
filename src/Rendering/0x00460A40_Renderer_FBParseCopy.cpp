#include <xutility>
#include <windows.h>
#undef FindResource
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <wchar.h>
#include <new>
#include "Renderer/FBBackbufferResource.h"
// The filter's partial dependency declarations are independent of the full headers.
// Give opaque four-byte words their original wide-buffer classification for /GS.
struct __declspec(align(4)) FilterStorageWord { wchar_t chars[2]; };
#define int FilterStorageWord
#define FrameBufferInstruction FrameBufferFilterInstruction
#define ECString FrameBufferFilterString
#include "Renderer/FrameBufferFilter.h"
#undef ECString
#undef FrameBufferInstruction
#undef int
#include "Renderer/FrameBufferInstruction.h"
#define FrameBufferInstruction BackbufferCopyInstruction
#define FBICopyBackbufferToTarget(target) FBICopyBackbufferToTarget(target) throw()
#include "Renderer/FBICopyBackbufferToTarget.h"
#undef FBICopyBackbufferToTarget
#undef FrameBufferInstruction
#define FrameBufferInstruction TargetCopyInstruction
#define FBICopyTargetToTarget(...) FBICopyTargetToTarget(__VA_ARGS__) throw()
#include "Renderer/FBICopyTargetToTarget.h"
#undef FBICopyTargetToTarget
#undef FrameBufferInstruction
// Retain the filter's out-of-line string ABI while isolating VC8's definitions.
#define wstring ECStringWideString
#define vector ECStringVector
#define _Vector_iterator ECStringVectorIterator
#include "ECBase/ECString.h"
#undef _Vector_iterator
#undef vector
#undef wstring
void* __cdecl operator_new(unsigned int);
namespace Graphics { class Driver { public: virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void GetDisplaySettings(void*); }; Driver* __cdecl GetCurrentDriver(); }
class RenderTargetObj;
namespace Renderer {


}
namespace Renderer {
class FrameBufferEffect { public: FrameBufferResource* FindResource(std::wstring*); };
void* __cdecl GetPreallocatedResource(int);
__forceinline FrameBufferResource* ResolveTarget(FrameBufferResource* r) {
    switch (r->kind) {
    case 0: return r;
    case 1: { register int index = ((FBBackbufferResource*)r)->sizeClass; return (FrameBufferResource*)GetPreallocatedResource(index); }
    default: return 0;
    }
}
bool __cdecl FBParseCopy(FrameBufferFilter*,FrameBufferEffect*);
}
#pragma strict_gs_check(on)
// FUNCTION: 0x00460A40
bool __cdecl Renderer::FBParseCopy(FrameBufferFilter* filter, FrameBufferEffect* effect)
{
    FrameBufferFilter* f = (FrameBufferFilter*)filter;
    FrameBufferEffect* e = (FrameBufferEffect*)effect;
    std::wstring source(wcstok(0,L" \t"));
    int mode = 5;
    wchar_t* token = wcstok(0,L" \t");
    while (_wcsicmp(token,L"to") == 0) {
        token = wcstok(0,L" \t");
        if (!token) return false;
    }
    std::wstring dest(token);
    int state = 0;
    token = wcstok(0,L" \t");
    while (token && state != 2) {
        switch (state) {
        case 0: state = _wcsicmp(token,L"filter") ? 2 : 1; break;
        case 1:
            if (!_wcsicmp(token,L"point")) mode = 6;
            else if (!_wcsicmp(token,L"linear")) mode = 7;
            state = 2; break;
        }
        token = wcstok(0,L" \t");
    }
    register FrameBufferInstruction* instruction;
    if (((ECBase::ECString*)&source)->EqualsNoCase(L"backbuffer")) {
        FrameBufferResource* dst = e->FindResource(&dest);
        if (!dst) return false;
        if (dst->kind != 0 && dst->kind != 1) return false;
        ResolveTarget(dst);
        int out[3];
        Graphics::GetCurrentDriver()->GetDisplaySettings(out);
        FBICopyBackbufferToTarget* created = new FBICopyBackbufferToTarget(dst);
        instruction = reinterpret_cast<FrameBufferInstruction*>(created);
    } else {
        FrameBufferResource* src = e->FindResource(&source);
        if (!src) return false;
        FrameBufferResource* dst = e->FindResource(&dest);
        if (!dst) return false;
        int srcKind = src->kind;
        int dstKind = dst->kind;
        if (srcKind != 0 || dstKind != 0) return false;
        FBICopyTargetToTarget* created = new FBICopyTargetToTarget((RenderTargetObj*)src,(RenderTargetObj*)dst,mode);
        instruction = reinterpret_cast<FrameBufferInstruction*>(created);
    }
    _ReadWriteBarrier();
    if (instruction) {
        if (instruction->enabled) { f->AddInstruction(instruction); return true; }
        delete instruction;
    }
    return false;
}



