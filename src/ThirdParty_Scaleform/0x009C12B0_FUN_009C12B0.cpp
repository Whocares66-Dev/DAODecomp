// Candidate for 0x009C12B0 FUN_009C12B0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#pragma pack(push, 4)
struct ValueSlot {
    unsigned char tag;   // +0
    unsigned char pad1[3];
    double num;          // +4 (packed: the double is 4-byte aligned)
    void FUN_00983360(); // releases the old contents when tag >= 5
};
#pragma pack(pop)

struct Holder {
    int unk0;
    ValueSlot* value;    // +4
    char* obj;           // +8
    bool FUN_00982E20(int value);
    void FUN_00982E40(const char* name, int a, int b);
};

// Stores the number held at obj's +0x30 (int64, converted to double) into the value slot, tagged as a number.
// FUNCTION: 0x009C12B0
void FUN_009C12B0(Holder* h)
{
    if (!h->FUN_00982E20(0x22)) {
        h->FUN_00982E40("Date", 0, 0);
        return;
    }
    char* base = h->obj ? h->obj - 0x10 : 0;
    double d = (double)*(__int64*)(base + 0x30);
    ValueSlot* v = h->value;
    if (v->tag >= 5)
        v->FUN_00983360();
    v->tag = 3;
    v->num = d;
}
