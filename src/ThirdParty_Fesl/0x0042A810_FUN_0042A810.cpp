#include <stdio.h>
extern char* DAT_00BF14F0;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE4350[];
extern const char DAT_00AE39F8[];
extern const char DAT_00AE433C[];
extern const char DAT_00AE4328[];
struct FeslBuf {
    char pad0[0x18]; int unk18;
    void Reset();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
};
// FUNCTION: 0x0042A810
void __stdcall FUN_0042A810(FeslBuf* buf, int expires, char** attributes, unsigned count) {
    int local_30[12];
    char* txn = DAT_00BF14F0;
    buf->Reset();
    buf->unk18 = 0x61636374;
    buf->FUN_00424690(DAT_00AE31D8, txn);
    buf->FUN_00424580(DAT_00AE4350, expires);
    buf->FUN_00424580(DAT_00AE39F8, count);
    for (unsigned i = 0; i < count; ++i) {
        sprintf((char*)local_30, DAT_00AE433C, i);
        buf->FUN_00424690((char*)local_30, attributes[i * 2]);
        sprintf((char*)local_30, DAT_00AE4328, i);
        buf->FUN_00424690((char*)local_30, attributes[i * 2 + 1]);
    }
}

