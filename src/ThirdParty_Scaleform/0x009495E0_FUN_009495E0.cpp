class GFxStream {
public:
    char pad0[0x15];
    unsigned char unk15;
    char pad16[0x12];
    int unk28;
    int unk2C;
    int unk30;
    unsigned char* unk34;

    void FUN_00915D20();
    void FUN_00915C40(int bytes);
};

class GFxLoadProcess {
public:
    char pad0[0x1c];
    char unk1C[0x14];
    GFxStream unk30;
    char pad68[0x310 - 0x68];
    GFxStream* unk310;

    __forceinline GFxStream* GetStream() {
        return unk310 ? unk310 : &unk30;
    }
};

class GFxLineStyle {
public:
    virtual ~GFxLineStyle() throw();
    char pad4[20];
    void FUN_009CFAF0(GFxLoadProcess* load, int tag);
};

class GFxArrayData {
public:
    GFxLineStyle* data;
    unsigned size;
    unsigned capacity;
    void FUN_00947970(unsigned newSize);
};

void FUN_009105E0(char* log, const char* format, ...);
void FUN_00910580(char* log, const char* format, ...);

__forceinline unsigned char ReadByte(GFxStream* s) {
    s->unk15 = 0;
    if (s->unk2C - s->unk28 < 1)
        s->FUN_00915D20();
    unsigned char value = s->unk34[s->unk28];
    ++s->unk28;
    return value;
}

__forceinline unsigned short ReadWord(GFxStream* s) {
    s->unk15 = 0;
    if (s->unk2C - s->unk28 < 2)
        s->FUN_00915C40(2);
    unsigned short value = (unsigned short)(s->unk34[s->unk28] | (s->unk34[s->unk28 + 1] << 8));
    s->unk28 += 2;
    return value;
}

// Reads line styles into the shape's optional array and returns their starting stream position.
// FUNCTION: 0x009495E0
int GFx_ReadLineStyles(GFxArrayData* array, GFxLoadProcess* load, int tag) {
    GFxStream* s = load->GetStream();
    unsigned count = ReadByte(s);
    char* log = load->unk1C;
    FUN_009105E0(log, "  GFx_ReadLineStyles: count = %d\n", count);
    if (count == 255) {
        s = load->GetStream();
        count = ReadWord(s);
        FUN_009105E0(log, "  GFx_ReadLineStyles: count2 = %d\n", count);
    }

    s = load->GetStream();
    int pos = s->unk30 - s->unk2C + s->unk28;
    if (array) {
        unsigned old = array->size;
        array->FUN_00947970(old + count);
        for (unsigned i = 0; i < count; ++i) {
            s = load->GetStream();
            s->unk15 = 0;
            ((GFxArrayData* volatile&)array)->data[old + i].FUN_009CFAF0(load, (int volatile&)tag);
        }
    } else if (count > 0) {
        FUN_00910580(log, "Error: GFx_ReadLineStyles, trying to read %d linestyles into no-style shape\n", count);
    }
    return pos;
}
