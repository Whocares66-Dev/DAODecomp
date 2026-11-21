#include <stdio.h>
#include <string.h>
struct Entry { char unk0[0x28]; char unk28[0x24]; char unk4C[0x28]; int unk74; char unk78[12]; char unk84; char unk85[3]; };
struct Group { char unk0[0x50]; Entry* unk50; Entry* unk54; char unk58[12]; };
struct FeslData { char unk0[0xe0]; Group* unkE0; Group* unkE4; };
__int64 FUN_00420BC0(short*, unsigned int);
// Appends active entries to the output and writes their checksum.
// FUNCTION: 0x00437C80
void __fastcall FUN_00437C80(FeslData* self, void*, char* out, unsigned int size) {
    int storage[24];
    if (out && size > 0x80) {
        out[0x80] = 0;
        Group* group = self->unkE0;
        Group* end = self->unkE4;
        Group* cursor = group;
        for (; group != end; ++group, ++cursor) {
            Entry* entry = cursor->unk50;
            Entry* endEntry = cursor->unk54;
            Entry* cursorEntry = entry;
            for (; entry != endEntry; ++entry, ++cursorEntry) {
                if (cursorEntry->unk84) {
                    sprintf((char*)storage, "%s;%s;%d@", cursorEntry->unk4C, cursorEntry->unk28, cursorEntry->unk74);
                    strcat(out + 0x80, (char*)storage);
                }
            }
        }
        __int64 checksum = FUN_00420BC0((short*)(out + 0x80), strlen(out + 0x80));
        sprintf(out, "%d;%I64d", 3, checksum);
    }
}


