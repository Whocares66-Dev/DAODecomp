#include <intrin.h>
struct Color { unsigned char a,b,c,d; };
struct Result { int pad[7]; Color color; int unk20; unsigned char unused:4; unsigned char flag:1; };
struct FUN_00994250_Class { int pad0[7]; unsigned char* target; Result* FUN_00994110(); void FUN_00994250(int value); };
// Updates a four-byte value and clears two flags when it changes.
// FUNCTION: 0x00994250
void FUN_00994250_Class::FUN_00994250(int value)
{
    Result* result = FUN_00994110();
    Color local; Color* selected;
    if (((unsigned char*)result)[0x24] & 0x10) selected = &result->color;
    else { local.c = 0; local.b = 0; local.a = 0; local.d = 0; selected = &local; }
    if (*(int*)selected != value) {
        _ReadWriteBarrier();
        ((unsigned char*)result)[0x24] |= 0x10;
        *(int*)&result->color = value;
        unsigned char* p = target; p[0x18] = 0; p[0x19] = 0;
    }
}




