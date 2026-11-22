#include "GFile.h"  // verified class header (tools/adopt.py)
#pragma pack(push, 4)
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
 // GFile::v15 is the LSeek slot; the header leaves its signature unspecified.
 typedef __int64 (__thiscall *LSeekSlot)(GFile*, __int64, int);
 return unk28 = (*reinterpret_cast<LSeekSlot**>(unk10))[15](unk10, offset, origin);
}


