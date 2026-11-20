// Candidate for 0x0094A5E0 FUN_0094A5E0. Check: python tools/daocheck.py <this file>

struct ScaleformValue {
    float value;
    float squaredQuarter;
    int pad[17];
    unsigned char flag4c;
    void FUN_009D5810(float value);
};

void __fastcall FUN_009D5830(void* p);

// Walker local: its done flag is the byte at +0x20.
struct FUN_0094A5E0_Iter {
    int pad[8];
    unsigned char done;
    int tail[0x14];
    void FUN_00947220(void* owner);
    void FUN_0094A210(ScaleformValue* v);
};

struct FUN_0094A5E0_Type {
    int pad[11];
    unsigned char flags2C;
    void FUN_0094A5E0(ScaleformValue* v, float f);
};

// Resets the value, stores bit 3 of this+0x2c at v+0x4c, then runs the walker until done.
// FUNCTION: 0x0094A5E0
void FUN_0094A5E0_Type::FUN_0094A5E0(ScaleformValue* v, float f)
{
    FUN_009D5830(v);
    v->FUN_009D5810(f);
    v->flag4c = (flags2C >> 3) & 1;
    FUN_0094A5E0_Iter it;
    it.FUN_00947220(this);
    while (it.done != 1) {
        it.FUN_0094A210(v);
    }
}
