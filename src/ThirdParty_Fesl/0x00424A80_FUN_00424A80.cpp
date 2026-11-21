#include <string.h>
struct UnnamedRecord { const char* unk0; const char* unk4; };
struct FUN_00424FC0_Type;
extern UnnamedRecord DAT_00BF17C8, DAT_00BF172C, DAT_00BF1738, DAT_00BF1744;
class FUN_00424FC0_Class {
public:
 FUN_00424FC0_Type* FUN_004209A0(UnnamedRecord*);
 FUN_00424FC0_Type* FUN_00424A80(const char*);
};
// Finds the record matching a name.
// FUNCTION: 0x00424A80
FUN_00424FC0_Type* FUN_00424FC0_Class::FUN_00424A80(const char* name) {
 if (!strcmp(name, DAT_00BF17C8.unk4)) return FUN_004209A0(&DAT_00BF17C8);
 if (!strcmp(name, DAT_00BF172C.unk4)) return FUN_004209A0(&DAT_00BF172C);
 if (!strcmp(name, DAT_00BF1738.unk4)) return FUN_004209A0(&DAT_00BF1738);
 if (!strcmp(name, DAT_00BF1744.unk4)) return FUN_004209A0(&DAT_00BF1744);
 return 0;
}
