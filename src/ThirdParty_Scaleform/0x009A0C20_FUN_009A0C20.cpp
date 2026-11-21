#include <intrin.h>
#include <string.h>
struct StringData { char pad[12]; char text[1]; };
struct StringRef {
    StringData* data;
    unsigned FUN_0090EEA0();
    void FUN_0090F390(int);
    void FUN_0090F610(const char*, unsigned);
};
int __stdcall FUN_0090F020(const char*, const char*, int);
void __fastcall FUN_00924950(int*);
struct ScaleformObject {
    char pad[0x10];
    StringRef str;
    char pad14[8];
    int* unk1C;
    char pad20[10];
    struct { unsigned short low:11; unsigned short active:1; unsigned short high:4; } unk2A;
    void FUN_009A0C20(const char*, unsigned);
};
// Updates the string and its associated flags.
// FUNCTION: 0x009A0C20
void ScaleformObject::FUN_009A0C20(const char* text, unsigned len) {
    if (len == -1) len = strlen(text);
    if ((unsigned char)(*(unsigned short*)&unk2A >> 11) & 1) {
        const char* current;
        if (str.FUN_0090EEA0() == len) {
            current = str.data->text;
            if (FUN_0090F020(current, text, len) == 0) goto update;
        }
        {
            if (unk1C) FUN_00924950(unk1C);
            unk1C = 0;
            _ReadWriteBarrier();
            unk2A.active = 0;
        }
    }
update:
    str.FUN_0090F390(0);
    str.FUN_0090F610(text, len);
    unk2A.low |= 4;
    if (!strchr(str.data->text, ',')) unk2A.high |= 1;
    else unk2A.high &= ~1;
}





