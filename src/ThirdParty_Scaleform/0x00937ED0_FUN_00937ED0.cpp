#include <intrin.h>
#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GRefCountBaseImpl {
public:
 GRefCountBaseImpl() throw();
 bool SetRefCountMode(unsigned);
 virtual ~GRefCountBaseImpl() throw();
 unsigned unk4, unk8, unkC;
};
int** __fastcall FUN_0090F280(int**);
class GASActionBufferData : public GRefCountBaseImpl {
public:
 int unk10, unk14, unk18; int* unk1C;
 virtual ~GASActionBufferData() throw();
 __forceinline GASActionBufferData() throw() { _ReadWriteBarrier(); unk10 = 0; unk14 = 0; unk18 = 0; FUN_0090F280(&unk1C); SetRefCountMode(1); }
 void FUN_00936A50(void*);
};
struct ActionOwner { int unk0; GASActionBufferData* unk4; };
// Allocates and initializes action buffer data, replacing the previous buffer.
// FUNCTION: 0x00937ED0
void __fastcall FUN_00937ED0(ActionOwner* owner, void*, void* arg) {
 GASActionBufferData* p = (GASActionBufferData*)GMemory::Alloc(0x20);
 if (p) { p->unk4 = 0x56471e89; p->unk8 = 0x9fe1234a; p = new(p) GASActionBufferData; } else p = 0;
 if (owner->unk4) {
   GRefCountBaseImpl* old = owner->unk4;
   ((void (__fastcall *)(void*, int))(*(void***)((char*)old + 8))[1])(old, 0);
 }
 owner->unk4 = p;
 p->FUN_00936A50(arg);
}


