class GFileConstants {
public:
    char pad0[0x40];
    int unk40;
    char pad44[8];
    int unk4C;
    char pad50[4];
    int unk54;
    int FUN_00916E00(char*, int);
    int FUN_00916F80(int);
};
void __fastcall FUN_00916C70(void*);
// Seeks forward by reading and discarding data, or moves within the buffer.
// FUNCTION: 0x00916F80
int GFileConstants::FUN_00916F80(int pos) {
    char buffer[4096];
    int end = unk40;
    if (pos < end) {
        if (pos >= end - unk54) {
            unk4C = pos;
            return pos;
        }
        FUN_00916C70(this);
    } else if (pos > end) {
        unk4C = end;
    }
    while (unk4C < pos) {
        int n = pos - unk4C;
        if (n >= 4096) n = 4096;
        if (!FUN_00916E00(buffer, n)) break;
    }
    return unk4C;
}
