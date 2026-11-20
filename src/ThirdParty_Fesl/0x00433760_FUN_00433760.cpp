#include <string.h>
struct RecordData {
    char text[64]; int unk40, unk44; unsigned char unk48;
    void FUN_00431710(int, int);
    __forceinline RecordData(const RecordData* src) {
        unk40 = 0; unk44 = 0; unk48 = 0;
        if (!src) text[0] = 0; else strncpy(text, src->text, 64);
        unk48 = src->unk48;
        FUN_00431710(src->unk40, src->unk44);
    }
};
struct CopyRecord {
    int kind; RecordData data;
    CopyRecord* FUN_00433760(const RecordData* src);
};
// Copies a record's text and associated fields into a type 7 record.
// FUNCTION: 0x00433760
CopyRecord* CopyRecord::FUN_00433760(const RecordData* src) { kind = 7; data.RecordData::RecordData(src); return this; }

