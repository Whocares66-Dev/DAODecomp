struct Flag { bool value; Flag() : value(false) {} Flag(const Flag& x) : value(x.value) {} };
struct Result {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6c(); virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7c(); virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8c(); virtual void f90(); virtual void f94(); virtual void f98(); virtual void f9c(); virtual void fa0(); virtual void fa4(); virtual void fa8(); virtual void fac(); virtual void fb0(); virtual void fb4(); virtual void fb8(); virtual void fbc(void*, bool*, Flag);
};
struct Entry { int unk0; Result* result; };
extern unsigned char DAT_00C3FB00, DAT_00C3FB01;
void FUN_00951960(void*, int, int);
void FUN_00951CA0(void*, int, int);
class ScaleformTarget {
 char pad0[0x18]; Entry* unk18; int unk1C; char pad20[0xa95]; bool unkAB5; char padAB6[2]; char unkAB8[0x14]; volatile int unkACC;
public:
 Result* FUN_0094EB00();
 void FUN_00952740();
};
// Updates the state at +0xab8 using the selected target or target list.
// FUNCTION: 0x00952740
void ScaleformTarget::FUN_00952740() {
 if (unkAB5) return;
 bool found = false;
 Result* result;
 if (unkACC && (result = FUN_0094EB00()) != 0) {
  result->fbc(unkAB8, &found, Flag());
 } else {
  for (int i = unk1C; i > 0; --i) {
   Result* item = unk18[i-1].result;
   item->fbc(unkAB8, &found, Flag());
  }
 }
 if (found) FUN_00951960(unkAB8, DAT_00C3FB01, 0);
 else FUN_00951CA0(unkAB8, DAT_00C3FB00, 0);
 unkAB5 = true;
}



