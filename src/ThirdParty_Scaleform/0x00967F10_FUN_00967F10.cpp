struct Callbacks { void (__fastcall *first)(void*); void (__fastcall *second)(void*, int); };
struct State {
 int unk0; int unk04; int pad08[3]; int unk14;
 __forceinline int Count() const { return ((unk0-unk04)>>4)+(unk14<<5)-32; }
};
struct Object {
 int pad0[2]; Callbacks* unk08; int pad0c[24]; int unk6c; int pad70[21]; int unkc4; int unkc8; State unkcc;
 unsigned char FUN_00967F10(int, int, int);
};
extern unsigned char __cdecl FUN_0093DDF0(int, int, int*, int*, int, int);
// Forwards arguments and calculated state to the helper, with callbacks around the call.
// FUNCTION: 0x00967F10
unsigned char Object::FUN_00967F10(int a, int b, int c) {
 int* p;
 if (this) { unk08->first(this); p = &unk6c; } else { p = 0; }
 int count = unkcc.Count();
 unsigned char result = FUN_0093DDF0(a,b,p,&unkc4,c,count);
 if (this) unk08->second(this,0);
 return result;
}

