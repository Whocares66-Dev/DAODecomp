#include <string.h>
extern int DAT_00AE5708;
extern int DAT_00AE8840;
extern int DAT_00AE8988;
namespace Fesl {
class FeslDateTime {
public:
 void FUN_0043C100(const FeslDateTime&);
 FeslDateTime* FUN_0043C3A0(const FeslDateTime&);
 int* unk0;
 int pad4[14];
 char unk3C[32];
 int unk5C, unk60, unk64;
 int* unk68;
 unsigned char unk6C, unk6D;
 unsigned short unk6E;
 unsigned char unk70, unk71, unk72, unk73, unk74;
};
}
// Copies the object and its embedded date and time.
// FUNCTION: 0x0043C3A0
Fesl::FeslDateTime* Fesl::FeslDateTime::FUN_0043C3A0(const FeslDateTime& other) {
 FUN_0043C100(other);
 unk0 = &DAT_00AE5708;
 unk5C = other.unk5C; unk60 = other.unk60; unk64 = other.unk64;
 unk68 = &DAT_00AE8840;
 unk6C = other.unk6C; unk6D = other.unk6D; unk6E = other.unk6E;
 unk68 = &DAT_00AE8988;
 unk70 = other.unk70; unk71 = other.unk71; unk72 = other.unk72;
 unk74 = other.unk74;
 strcpy(unk3C, other.unk3C);
 return this;
}

