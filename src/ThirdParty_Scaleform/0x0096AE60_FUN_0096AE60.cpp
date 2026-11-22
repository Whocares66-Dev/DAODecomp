#include "GFxStream.h"  // verified class header (tools/adopt.py)
class GFxStreamOperations : public GFxStream {
public:
 __forceinline unsigned short Read16() {
 reinterpret_cast<unsigned char*>(&unk14)[1] = 0;
 if (unk2C - unk28 < 2) FUN_00915C40(2);
 int cursor = unk28;
 unsigned short value = (reinterpret_cast<unsigned char*>(unk34)[cursor + 1] << 8) | reinterpret_cast<unsigned char*>(unk34)[cursor];
 unk28 = cursor + 2;
 return value;
 }
 int FUN_00915AD0(); bool FUN_00915C40(int); void FUN_00915E80(); int FUN_00916130(int*);
};
class ArrayData { public: int unk0, unk4; void FUN_004172D0(unsigned); };
class GFxSprite;
class Object {
public:
 char pad0[0x30]; GFxStream stream; char pad70[0x2e4-0x70];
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
 if (!stream) stream = &obj->stream;
 unsigned end = static_cast<GFxStreamOperations*>(stream)->FUN_00915AD0();
 obj->unk2E4 = 1;
 obj->unk2E8 = this;
 unsigned short value = static_cast<GFxStreamOperations*>(stream)->Read16();
 unk18 = value;
 if (unk18 < 1) unk18 = 1;
 unk20.FUN_004172D0(unk18);
 FUN_00910540(stream, "  frames = %d\n", unk18);
 unk1C = 0;
 while ((unsigned)(stream->unk30 - stream->unk2C + stream->unk28) < end) {
  int tag[4];
  unsigned type = static_cast<GFxStreamOperations*>(stream)->FUN_00916130(tag);
  if (type == 1) {
   if (unk1C == unk20.unk4) unk20.FUN_004172D0(unk20.unk4 + 1);
   obj->FUN_0091E8E0();
   FUN_00910540(stream, "  ShowFrame (sprite, char id = %d)\n", id);
   ++unk1C;
  } else {
   Loader loader = 0;
   if (type < 0x55) loader = PTR_NoOp_8_00c16db0[type];
   else if (type - 1000 <= 5) loader = DAT_00c15f64[type];
   if (loader) loader(obj, tag);
   else FUN_00910540(stream, "*** no tag loader for type %d\n", type);
  }
  static_cast<GFxStreamOperations*>(stream)->FUN_00915E80();
 }
 if (obj->unk2F0[obj->unk2E4 * 3] > 0 || (obj->unk2E4 == 0 && obj->unk308 > 0)) obj->FUN_0091E8E0();
 obj->unk2E4 = 0; obj->unk2E8 = 0;
 FUN_00910540(stream, "  -- sprite END, char id = %d --\n", id);
}

