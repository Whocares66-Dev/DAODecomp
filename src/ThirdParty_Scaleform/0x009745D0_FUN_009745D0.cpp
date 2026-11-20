#include <new>
struct FUN_00973DE0_Type { int unk00, unk04, unk08, pad0c, unk10, unk14; volatile int unk18, unk1c, unk20, unk24, unk28, unk2c; int pad30[3]; unsigned char unk3c; int unk40, unk44, unk48, unk4c, unk50, unk54, unk58; FUN_00973DE0_Type(int, int, int) throw(); };
int FUN_009AF320();
struct FUN_009745D0_Type { int flags; int unk04; int pad08[5]; unsigned char unk1c; int pad20[4]; FUN_00973DE0_Type* FUN_009745D0(FUN_00973DE0_Type* out); };
// FUNCTION: 0x009745D0
FUN_00973DE0_Type* FUN_009745D0_Type::FUN_009745D0(FUN_00973DE0_Type* out) {
 unsigned char flag = (unsigned char)(((unsigned)flags >> 31) & 1);
 int count;
 if (flag) count = unk1c; else count = unk04;
 char* first = (char*)this + 0x1e;
 if (!flag) first = (char*)this + 0x2a;
 int value = FUN_009AF320();
 __assume(out != 0);
 new (out) FUN_00973DE0_Type((int)first, count, value);
 return out;
}
