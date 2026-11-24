#include "GFxStream.h"  // verified class header (tools/adopt.py)
class ArrayData { public: int unk0, unk4; void FUN_004172D0(unsigned); };
class GFxSprite;
class Object {
public:
 char pad0[0x30]; char stream[0x2e4-0x30];
 int unk2E4; GFxSprite* unk2E8; int unk2EC; unsigned unk2F0[6]; unsigned unk308; int unk30C; GFxStream* unk310;
 void FUN_0091E8E0();
};
class GFxSprite { public: char pad0[0x18]; int unk18, unk1C; ArrayData unk20; void FUN_0096AE60(Object*, unsigned short); };
typedef void (__stdcall *Loader)(Object*, int*);
extern Loader PTR_NoOp_8_00c16db0[];
extern Loader DAT_00c15f64[];
void __cdecl FUN_00910540(GFxStream*, const char*, ...);
// Reads a sprite's frame count and dispatches its tags.
// FUNCTION: 0x0096AE60
void GFxSprite::FUN_0096AE60(Object* obj, unsigned short id) {
 GFxStream* stream = obj->unk310;
 if (!stream) stream = (GFxStream*)obj->stream;
 unsigned end = stream->GetTagEndPosition();
 obj->unk2E4 = 1;
 obj->unk2E8 = this;
 unsigned short value = stream->ReadU16();
 unk18 = value;
 if (unk18 < 1) unk18 = 1;
 unk20.FUN_004172D0(unk18);
 FUN_00910540(stream, "  frames = %d\n", unk18);
 unk1C = 0;
 while ((unsigned)stream->Tell() < end) {
  GFxTagInfo tag;
  unsigned type = stream->OpenTag(&tag);
  if (type == 1) {
   if (unk1C == unk20.unk4) unk20.FUN_004172D0(unk20.unk4 + 1);
   obj->FUN_0091E8E0();
   FUN_00910540(stream, "  ShowFrame (sprite, char id = %d)\n", id);
   ++unk1C;
  } else {
   Loader loader = 0;
   if (type < 0x55) loader = PTR_NoOp_8_00c16db0[type];
   else if (type - 1000 <= 5) loader = DAT_00c15f64[type];
   if (loader) loader(obj, (int*)&tag);
   else FUN_00910540(stream, "*** no tag loader for type %d\n", type);
  }
  stream->CloseTag();
 }
 if (obj->unk2F0[obj->unk2E4 * 3] > 0 || (obj->unk2E4 == 0 && obj->unk308 > 0)) obj->FUN_0091E8E0();
 obj->unk2E4 = 0; obj->unk2E8 = 0;
 FUN_00910540(stream, "  -- sprite END, char id = %d --\n", id);
}

