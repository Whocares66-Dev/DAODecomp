#include <windows.h>
class GRefCountBaseImpl { public: GRefCountBaseImpl(); bool SetRefCountMode(unsigned); virtual ~GRefCountBaseImpl() throw() {} int unk4; int unk8; int unkC; };
namespace GMemory { void __stdcall Free(void*); }
struct Obj { void* FUN_0090FCC0(void*); };
struct Object { char* p; Obj* FUN_0090F2A0(const char*); };
struct RCPtr { int* p; void Assign(const RCPtr&); };
int** __fastcall FUN_0090F280(int**);
struct Ref { int unk0, unk4; struct VTable { void (__thiscall *add)(Ref*); void (__fastcall *release)(Ref*, int); } *vt; };
class GFxSystemFontResourceKey : public GRefCountBaseImpl { public: Ref* unk10; RCPtr unk14; int unk18; GFxSystemFontResourceKey(char*, unsigned, Ref*) throw(); virtual ~GFxSystemFontResourceKey() throw(); };
// Constructs a system font resource key and retains its resource.
// FUNCTION: 0x0095EA30
GFxSystemFontResourceKey::GFxSystemFontResourceKey(char* name, unsigned flags, Ref* resource) throw() {
    *(Ref* volatile*)&unk10 = 0;
    FUN_0090F280(&unk14.p);
    SetRefCountMode(1);
    Object temp;
    unk14.Assign(*(RCPtr*)temp.FUN_0090F2A0(name)->FUN_0090FCC0(&name));
    char* p = name;
    if ((InterlockedExchangeAdd((LONG*)(p+8),-1)-1)==0) GMemory::Free(p);
    p = temp.p;
    if ((InterlockedExchangeAdd((LONG*)(p+8),-1)-1)==0) GMemory::Free(p);
    unk18 = flags & 3;
    if (resource) resource->vt->add(resource);
    if (unk10) unk10->vt->release(unk10, 0);
    unk10 = resource;
}

