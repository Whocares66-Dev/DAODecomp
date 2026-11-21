class GDateTime {
public:
    char pad[0x30];
    __int64 unk30;
    int unk38, unk3C, unk40;
    void FUN_009C0CA0();
    void FUN_009C0E00(__int64 value);
};
__forceinline bool leap(int y) { return y % 4 == 0 && (y - (y / 100) * 100 != 0 || y - (y / 400) * 400 == 0); }
// Converts a millisecond count into calendar fields.
// FUNCTION: 0x009C0E00
void GDateTime::FUN_009C0E00(__int64 value) {
    __int64 days = value / 86400000;
    unk38 = (int)(value % 86400000);
    __int64 rem = days % 146097;
    unk3C = (int)(days / 146097) * 400 + 1970;
    while (rem >= 365 + (leap(unk3C) != false)) {
        rem -= 365 + (leap(unk3C) != false);
        ++unk3C;
    }
    unk40 = (int)rem;
    unk30 = value;

    FUN_009C0CA0();
}



