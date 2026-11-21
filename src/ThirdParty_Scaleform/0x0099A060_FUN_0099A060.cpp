extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Bounds { int unk0; float low; int unk8; float high; };
class ScaleformObject {
public:
 char pad0[0x40]; unsigned count;
 Bounds* FUN_009966E0();
 unsigned FUN_009966A0();
 unsigned FUN_009975E0();
 unsigned FUN_009968A0(unsigned, float);
};
class ThisObject {
public:
 char pad0[0x10]; ScaleformObject* object; char pad14[0xc]; unsigned current; char pad24[0x1c]; float timer; float last; char pad48[8]; float value; char pad54[0x10]; struct { unsigned short b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, rest:10; } flags;
 void FUN_00999880(unsigned, bool);
 void FUN_0099A040(unsigned);
 void FUN_0099A060(float);
};
// Updates the timer and selects a value based on the current bounds.
// FUNCTION: 0x0099A060
void ThisObject::FUN_0099A060(float t) {
 float delta = t - last;
 last = t;
 if (((unsigned char)~flags.b0 & 1)) {
  double v = delta + timer;
  if (v > 0.5) {
   if (!((unsigned char)(*(unsigned short*)&flags >> 4) & 1)) {
    if ((unsigned char)(*(unsigned short*)&flags >> 3) & 1) {
     flags.b3 = 0;
     (volatile float&)timer = 0.0f;
     _ReadWriteBarrier();
     flags.b4 = 0;
     goto next;
    }
    flags.b3 = 1;
   }
   flags.b4 = 0;
   timer = 0.0f;
  } else timer = v;
 }
next:
 if ((unsigned char)(*(unsigned short*)&flags >> 5) & 1) {
  double val = value;
  if (object->FUN_009966E0()->low >= val) {
   if (object->count > 0) {
    unsigned n = object->FUN_009968A0(object->count - 1, value);
    if (n != current) FUN_00999880(n, flags.b1);
   }
  } else if (object->FUN_009966E0()->high <= (val = value)) {
   unsigned n = object->FUN_009975E0() + 1;
   if (n < object->FUN_009966A0()) {
    ScaleformObject* obj = object;
    unsigned result = obj->FUN_009968A0(n, value);
    if (result != current) FUN_0099A040(result);
   }
  }
 }
}
