#include <intrin.h>
#include <wchar.h>
#include <new>
#include "Renderer/FBBackbufferResource.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int);
namespace std { class wstring { wchar_t pad[14]; public: wstring(const wchar_t*); ~wstring(); }; }
namespace ECBase { class ECString { public: bool EqualsNoCase(const wchar_t*); }; }
namespace Graphics { class Driver { public: virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void GetDisplaySettings(void*); }; Driver* __cdecl GetCurrentDriver(); }
class RenderTargetObj;
namespace Renderer {


}
namespace Renderer {
class FrameBufferInstruction { public: virtual ~FrameBufferInstruction(); bool unk4; };
class FBICopyBackbufferToTarget : public FrameBufferInstruction { public: int pad[2]; FBICopyBackbufferToTarget(void*) throw(); };
class FBICopyTargetToTarget : public FrameBufferInstruction { public: int pad[4]; FBICopyTargetToTarget(RenderTargetObj*,RenderTargetObj*,int) throw(); };
class FrameBufferEffect { public: FrameBufferResource* FindResource(std::wstring*); };
class FrameBufferFilter { public: void AddInstruction(void*); };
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
        instruction = created;
    } else {
        FrameBufferResource* src = e->FindResource(&source);
        if (!src) return false;
        FrameBufferResource* dst = e->FindResource(&dest);
        if (!dst) return false;
        int srcKind = src->kind;
        int dstKind = dst->kind;
        if (srcKind != 0 || dstKind != 0) return false;
        FBICopyTargetToTarget* created = new FBICopyTargetToTarget((RenderTargetObj*)src,(RenderTargetObj*)dst,mode);
        instruction = created;
    }
    _ReadWriteBarrier();
    if (instruction) {
        if (instruction->unk4) { f->AddInstruction(instruction); return true; }
        delete instruction;
    }
    return false;
}



