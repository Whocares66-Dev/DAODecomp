#include <string.h>
#include <intrin.h>
struct RCPtr {
    char* p;
    int FUN_0090EEA0();
    void Assign(const RCPtr& other);
};
int __stdcall FUN_0090F000(char*, char*);
void __fastcall FUN_00924950(int*);
__forceinline int compareStrings(char* a, char* b) { char* y = b + 12; char* x = a + 12; return FUN_0090F000(x,y); }
struct GFxUnknown {
    char pad0[0x10];
    RCPtr unk10;
    char pad14[8];
    int* unk1C;
    char pad20[10];
    unsigned short unk2A;
    void FUN_009A0B80(const RCPtr&);
};
// Updates the stored string and its associated flags.
// FUNCTION: 0x009A0B80
void GFxUnknown::FUN_009A0B80(const RCPtr& value) {
    if ((unsigned char)(unk2A >> 11) & 1) {
        if (unk10.FUN_0090EEA0() != const_cast<RCPtr&>(value).FUN_0090EEA0() ||
            compareStrings(unk10.p, value.p)) {
            if (unk1C) FUN_00924950(unk1C);
            unk1C = 0; _ReadWriteBarrier();
            unk2A &= 0xf7ff;
        }
    }
    unk10.Assign(value);
    unk2A |= 4;
    if (strchr(unk10.p + 12, ',' ) == 0) unk2A |= 0x1000;
    else unk2A &= 0xefff;
}




