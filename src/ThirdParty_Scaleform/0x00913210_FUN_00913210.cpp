// Candidate for 0x00913210 FUN_00913210. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Text {
    int value;
    void FUN_0090F6E0(const char* s);
};

struct Record {
    void FUN_00913210(unsigned short, int, const char*, const char*, int);
    int unk00;
    int unk04;
    int unk08;
    unsigned short unk0C;
    char pad0E[2];
    union {
        int unk10;
        struct {
            int pad10;
            Text first;
            Text second;
        } strings;
    };
};

// FUNCTION: 0x00913210
void Record::FUN_00913210(unsigned short a, int b, const char* c, const char* d, int e) {
    unk0C = a;
    unk00 = b;
    if (!d) d = "";
    strings.first.FUN_0090F6E0(d);
    if (!c) c = "";
    strings.second.FUN_0090F6E0(c);
    unk08 = strings.second.value + 12;
    unk04 = strings.first.value + 12;
    unk10 = e;
}
