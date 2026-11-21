namespace GMemory { void* __stdcall Alloc(unsigned); }
struct Stream { char pad0[0x15]; unsigned char unk15; char pad16[0x12]; int pos, end; int unk30; unsigned char* data; void FUN_00915C40(int); };
struct Data { unsigned char flags; unsigned char pad1, pad2, pad3; void* value; int rest[8]; Data() throw();
 static __forceinline void* operator new(unsigned n) throw() { return GMemory::Alloc(n); } void FUN_009CF480(void*, int); };

void __fastcall FUN_009CEB60(Data*);
struct FUN_0091DA40_this { char pad0[0x30]; Stream sub; char pad68[0x2a8]; Stream* unk310; void FUN_0091DA40(unsigned char*, int); int FUN_009CE190(); };
struct FUN_009CFAF0_this { int unk0; unsigned short unk4; short pad6; void* unk8; Data* unkC; unsigned short unk10; short pad12; float unk14; void FUN_009CFAF0(FUN_0091DA40_this*, int); };
__forceinline unsigned short ReadU16(Stream* s) {
 s->unk15 = 0;
 if (s->end - s->pos < 2) s->FUN_00915C40(2);
 unsigned short v = (s->data[s->pos+1] << 8) | s->data[s->pos];
 s->pos += 2; return v;
}
// Reads a resource record and its optional nested data.
// FUNCTION: 0x009CFAF0
void FUN_009CFAF0_this::FUN_009CFAF0(FUN_0091DA40_this* input, int version) {
 Stream* s = input->unk310 ? input->unk310 : &input->sub;
 unk4 = ReadU16(s);
 unsigned short flags = 0;
 if (version == 0x53) {
  s = input->unk310 ? input->unk310 : &input->sub;
  flags = ReadU16(s);
  unk10 = flags;
  if (flags & 0x20) unk14 = (float)((unsigned short)input->FUN_009CE190() * 0.00390625);
 }
 if (flags & 8) {
  Data local;
  

  unkC = new Data;
  Data* d = unkC ? unkC : &local;
  d->FUN_009CF480(input, version);
  if (!d->flags) { unk8 = d->value; FUN_009CEB60(&local); return; }
  if ((d->flags & 0x10) && d->value && *(unsigned short*)((char*)d->value + 0x12) > 0) unk8 = *(void**)(*(char**)((char*)d->value + 0x14) + 4);
  FUN_009CEB60(&local);
 } else input->FUN_0091DA40((unsigned char*)&unk8, version);
}


