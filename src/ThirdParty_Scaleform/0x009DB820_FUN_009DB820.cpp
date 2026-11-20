#include <new>
struct RefCountedObject;
void __fastcall FUN_009449A0(unsigned int* p);
void __fastcall FUN_00948990(RefCountedObject* p);
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GFxShapeWithStyles { public: GFxShapeWithStyles(unsigned int value) throw(); };
struct Inner { int unk0,unk4,unk8,unkC; GFxShapeWithStyles* unk10; int pad14[0x78/4]; unsigned char unk8C; void FUN_009DB820(); };
// FUNCTION: 0x009DB820
void Inner::FUN_009DB820() {
 FUN_009449A0((unsigned int*)((char*)this+0x14));
 GFxShapeWithStyles* shape;
 void* memory=GMemory::Alloc(0x88);
 if (memory != 0) { shape = new(memory) GFxShapeWithStyles(0x1fe2); } else { shape = 0; }
 if(unk10) FUN_00948990((RefCountedObject*)unk10);
 unk10=shape;
 unk8C=0;
}


