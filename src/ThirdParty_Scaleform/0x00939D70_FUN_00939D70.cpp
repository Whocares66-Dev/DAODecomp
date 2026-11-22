#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
struct Object;
struct Dispatch { void* unk0; void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; Dispatch* unk8; };
struct State { Object* unk0; Object* unk4; unsigned char unk8; };
void __fastcall FUN_00980BF0(State*);
struct GMemory { static void __stdcall Free(void*); };
struct Holder { void* t; void FUN_00924F90(); };


void __fastcall FUN_00926390(void*);
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
 virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6();
 virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
 virtual void vf11(); virtual void vf12();
 virtual bool vf13(GASEnvironment*, char*, GASValue*);
 virtual void vf15();
 Holder unk18; State unk1C; void* unk28; int unk2C; Object* unk30; Object* unk34; int unk38; State unk3C;
 virtual ~GASObject() throw() { void* p = unk28; if (p) { FUN_00926390(p); GMemory::Free(p); } FUN_00980BF0(&unk1C); unk18.FUN_00924F90(); }
};
// Releases owned state and object resources.
// FUNCTION: 0x00939D70
void __fastcall FUN_00939D70(GASObject* p) {
 FUN_00980BF0(&p->unk3C);
 if (p->unk34) p->unk34->unk8->release(p->unk34, 0);
 if (p->unk30) p->unk30->unk8->release(p->unk30, 0);
 p->GASObject::~GASObject();
}


