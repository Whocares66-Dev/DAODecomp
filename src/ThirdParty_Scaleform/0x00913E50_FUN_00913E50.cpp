namespace GMemory { void __stdcall Free(void*); }
struct Stub;
void FUN_00910540(Stub*, const char*, ...);
struct FUN_00916630_Stream {
 char pad0[0x15]; bool unk15; char pad16[0x12]; int unk28, unk2C, unk30; unsigned char* unk34;
 void FUN_00915C40(int); char* FUN_009160B0();
};
struct Record { void FUN_00913210(unsigned short, int, const char*, const char*, int); void FUN_00913E50(FUN_00916630_Stream*, int); };
// Reads export information from a stream and stores it in the record.
// FUNCTION: 0x00913E50
void Record::FUN_00913E50(FUN_00916630_Stream* s, int type) {
 int flags = 0;
 s->unk15 = 0;
 if (s->unk2C - s->unk28 < 2) s->FUN_00915C40(2);
 int pos = s->unk28;
 unsigned char* p = s->unk34 + pos;
 unsigned short version = (s->unk34[pos + 1] << 8) | s->unk34[pos];
 s->unk28 = pos + 2;
 if (version >= 0x10a) {
  s->unk15 = 0;
  if (s->unk2C - s->unk28 < 4) s->FUN_00915C40(4);
  pos = s->unk28; p = s->unk34 + pos;
  int value = (((p[3] << 8) | p[2]) << 16) | (s->unk34[pos + 1] << 8) | s->unk34[pos];
  s->unk28 = pos + 4;
  flags = value;
 }
 s->unk15 = 0;
 if (s->unk2C - s->unk28 < 2) s->FUN_00915C40(2);
 pos = s->unk28; p = s->unk34 + pos;
 unsigned short fmt = (s->unk34[pos + 1] << 8) | s->unk34[pos];
 s->unk28 = pos + 2;
 char* prefix = s->FUN_009160B0();
 char* name = s->FUN_009160B0();
 FUN_00910540((Stub*)s, "  ExportInfo: tagType = %d, tool ver = %d.%d, imgfmt = %d, prefix = '%s', swfname = '%s', flags = 0x%X\n", type, version >> 8, version & 255, fmt, prefix, name, flags);
 FUN_00913210(version, fmt, name, prefix, flags);
 GMemory::Free(prefix); GMemory::Free(name);
}

