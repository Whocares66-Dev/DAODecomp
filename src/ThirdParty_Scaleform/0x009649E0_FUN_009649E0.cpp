namespace GMemory { void __stdcall Free(void*); }
struct FUN_00916630_Stream {
 char pad0[0x15]; bool unk15; char pad16[0x12]; int unk28, unk2C, unk30; unsigned char* unk34;
 void FUN_00915D20(); char* FUN_009160B0(); bool FUN_00915AF0();
};
void FUN_00910540(FUN_00916630_Stream*, const char*, ...);
struct FUN_009649E0_Object {
 char pad0[0x1c]; unsigned int unk1C; char* unk20;
 void FUN_009637A0(FUN_00916630_Stream*);
 void FUN_009649E0(FUN_00916630_Stream*, int);
};
// Reads font information and flags from a stream.
// FUNCTION: 0x009649E0
void FUN_009649E0_Object::FUN_009649E0(FUN_00916630_Stream* stream, int tag) {
 if (unk20) { GMemory::Free(unk20); unk20 = 0; }
 unk20 = stream->FUN_009160B0();
 stream->unk15 = 0;
 if (stream->unk2C - stream->unk28 < 1) stream->FUN_00915D20();
 unsigned char flags = stream->unk34[stream->unk28++];
 unsigned char lang = 0;
 if (tag == 0x3e) {
  stream->unk15 = 0;
  if (stream->unk2C - stream->unk28 < 1) stream->FUN_00915D20();
  lang = stream->unk34[stream->unk28++];
 }
 if (flags & 0x10) unk1C = (unk1C & ~0x100) | 0x200;
 else if (flags & 8) unk1C = (unk1C & ~0x200) | 0x100;
 else unk1C &= ~0x300;
 if (flags & 4) unk1C |= 1; else unk1C &= ~1;
 if (flags & 2) unk1C |= 2; else unk1C &= ~2;
 if (flags & 1) unk1C |= 0x8000; else unk1C &= ~0x8000;
 if (stream->FUN_00915AF0()) {
  if (tag == 0xd) FUN_00910540(stream, "reading DefineFontInfo\n"); else FUN_00910540(stream, "reading DefineFontInfo2\n");
  FUN_00910540(stream, "  Name = %s\n", unk20 ? unk20 : "(none)");
  unsigned int cp = unk1C & 0x300;
  const char* name = "Unicode";
  if (cp == 0x200) name = "ShiftJIS"; else if (cp == 0x100) name = "ANSI";
  FUN_00910540(stream, "  CodePage = %s, Italic = %d, Bold = %d\n", name, (unsigned char)unk1C & 1, (unk1C >> 1) & 1);
  if (tag == 0x3e) FUN_00910540(stream, "  LangCode = %d\n", lang);
 }
 FUN_009637A0(stream);
}

