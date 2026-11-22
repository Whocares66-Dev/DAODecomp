#include <string.h>
#include "GFile.h"  // verified class header (tools/adopt.py)
class FUN_00915D70_Context {
public:
 char pad0[0x10]; GFile* unk10; char pad14[0x14]; unsigned unk28, unk2C; int unk30; char* unk34;
 int FUN_00915D70(char*, unsigned);
};
// Reads buffered bytes and then reads the remainder from the underlying file.
// FUNCTION: 0x00915D70
int FUN_00915D70_Context::FUN_00915D70(char* dst, unsigned len) {
 unsigned count = 0;
 if (!unk2C) unk30 = (*reinterpret_cast<int (__thiscall ***)(GFile*)>(unk10))[4](unk10);
 if (unk28 < unk2C) {
  count = len; if (count >= unk2C - unk28) count = unk2C - unk28;
  memmove(dst, unk34 + unk28, count);
  unk28 += count; len -= count; dst += count;
 }
 if (unk28 >= unk2C) { unk2C = 0; unk28 = 0; }
 if (len) {
  int n = (*reinterpret_cast<int (__thiscall ***)(GFile*, void*, int)>(unk10))[10](unk10, dst, len);
  unk30 += n; count += n;
  if (n < (int)len) memset(dst + n, 0, len - n);
 }
 return count;
}



