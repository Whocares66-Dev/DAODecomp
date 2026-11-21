#pragma pack(push, 4)
class GFile {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual __int64 LSeek(__int64, int);
};
class GBufferedFile {
public:
 virtual void v0();
 int pad04[3]; GFile* unk10; void* unk14; int unk18; unsigned unk1C, unk20, unk24; __int64 unk28;
 void FlushBuffer();
 __int64 LSeek(__int64 offset, int origin);
};
#pragma pack(pop)
// FUNCTION: 0x0041C1C0
__int64 GBufferedFile::LSeek(__int64 offset, int origin) {
 if (origin == 1) {
  if (offset + unk1C < unk20) {
   unk1C += (unsigned)offset;
   return unk28 + unk1C - unk20;
  }
 } else if (origin == 0) {
  if (offset >= unk28 - unk20 && offset < unk28) {
   unk1C = unk20 + (unsigned)offset - (unsigned)unk28;
   return unk28 + unk1C - unk20;
  }
 }
 FlushBuffer();
 return unk28 = unk10->LSeek(offset, origin);
}


