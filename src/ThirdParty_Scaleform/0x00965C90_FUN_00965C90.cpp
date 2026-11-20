namespace GMemory { void* __stdcall Alloc(unsigned); }
void* operator new(unsigned, void* p) { return p; }
struct Ref { int unk0; int unk4; int unk8; int refs; void FUN_009802B0(); };
struct Result { Ref* object; int unk4; int unk8; int unkC; unsigned char unk10; Result* Init(int**); };
struct ScaleformObject { char pad0[0x13c]; int* unk13C; char pad140[0x84]; Result* unk1C4; void FUN_00965C90(Ref* p); };
// Assigns a reference and updates the result's cached value.
// FUNCTION: 0x00965C90
void ScaleformObject::FUN_00965C90(Ref* p) {
 if (!unk1C4) { void* mem = GMemory::Alloc(0x14); unk1C4 = mem ? ((Result*)mem)->Init(&unk13C) : 0; }
 Result* r = unk1C4;
 ++p->refs;
 Ref* old = r->object;
 if (--old->refs == 0) old->FUN_009802B0();
 r->object = p;
 unk1C4->unk10 |= 1;
 unk1C4->unk8 = unk1C4->object->unk0;
 if (--p->refs == 0) p->FUN_009802B0();
}

