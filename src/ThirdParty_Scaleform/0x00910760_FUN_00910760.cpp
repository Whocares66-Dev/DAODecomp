struct ResourceId { unsigned value; ResourceId(unsigned v):value(v) {} ResourceId(const ResourceId& r):value(r.value) {} };
struct GFxImageResourceCreator;
struct GFxStream {
 char pad0[0x10]; void* unk10; char pad14; char unk15; char pad16[0x12]; int unk28, unk2C; int unk30; unsigned char* unk34;
 void FUN_00915C40(int);
};
struct GFxLoadProcess {
 char pad0[0x18]; void* unk18; char pad1c[0x14]; GFxStream unk30; char pad68[0x24c]; void* unk2B4; char pad2b8[0x58]; GFxStream* unk310;
 void FUN_0091ED20(ResourceId, GFxImageResourceCreator*);
};
void FUN_0090CDB0(GFxStream*, const char*);
void __fastcall FUN_00915D30(GFxStream*);
typedef void (__thiscall *V0)(void*);
typedef GFxImageResourceCreator* (__thiscall *V1)(void*, void*);
typedef void (__fastcall *V2)(void*, int);
// Loads JPEG image data and registers the resulting image resource.
// FUNCTION: 0x00910760
void __stdcall FUN_00910760(GFxLoadProcess* p, int unused) {
 GFxStream* s = p->unk310;
 if (!s) s = &p->unk30;
 s->unk15 = 0;
 if (s->unk2C - s->unk28 < 2) s->FUN_00915C40(2);
 unsigned short id = s->unk34[s->unk28+1] << 8; id |= s->unk34[s->unk28]; s->unk28 += 2;
 void* jpeg = *(void**)((char*)p->unk18 + 0x2c);
 GFxImageResourceCreator* result = 0;
 if (!jpeg) {
  s = p->unk310; if (!s) s = &p->unk30;
  FUN_0090CDB0(s, "Error: Jpeg System is not installed - can't load jpeg image data\n");
 } else {
  s = p->unk310; if (!s) s = &p->unk30;
  FUN_00915D30(s);
  void* file = p->unk2B4;
  if (!file) {
   s = p->unk310; if (!s) s = &p->unk30;
   FUN_00915D30(s);
   V1 volatile* table = *(V1 volatile**)jpeg;
   file = s->unk10;
   result = table[2](jpeg, file);
  } else {
   (*(V0 volatile**)file)[1](file);
   result = (*(V1 volatile**)jpeg)[4](jpeg, file);
  }
 }
 p->FUN_0091ED20(id, result);
 if (result) (*(V2**)((char*)result + 8))[1](result, 0);
}
