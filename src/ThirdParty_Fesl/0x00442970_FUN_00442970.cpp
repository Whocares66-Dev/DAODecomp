struct Copy36 { int values[9]; };
#pragma pack(push, 1)
typedef struct {
    int unk0;
    char unk4[128];
    int unk84;
    int unk88, unk8C, unk90, unk94, unk98;
    char unk9C[12];
    unsigned char unkA8;
    char padA9[7];
    int unkB0, unkB4;
    char unkB8;
    Copy36 unkB9;
    unsigned char unkDD;
    void* FUN_00442970(const void* source);
} Data;
#pragma pack(pop)
// Copies the populated fields of an object.
// FUNCTION: 0x00442970
void* Data::FUN_00442970(const void* source) {
    Data* dst = this;
    const Data* src = (const Data*)source;
    for (int i = 0; i < 128; ++i) dst->unk4[i] = src->unk4[i];
    dst->unk88 = src->unk88;
    dst->unk8C = src->unk8C;
    dst->unk90 = src->unk90;
    dst->unk94 = src->unk94;
    dst->unk98 = src->unk98;
    for (int j = 0; j < 12; ++j) dst->unk9C[j] = src->unk9C[j];
    dst->unkA8 = src->unkA8;
    dst->unkB0 = src->unkB0;
    dst->unkB4 = src->unkB4;
    dst->unkB8 = src->unkB8;

    dst->unkB9 = src->unkB9;
    dst->unkDD = src->unkDD;
    return dst;
}


