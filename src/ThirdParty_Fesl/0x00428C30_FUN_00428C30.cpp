#include <string.h>

struct FeslBuf {
    int unk0, unk4, unk8;
    char* cur;
    int unk10, unk14;
    int unk18, unk1C;
    int unk20;
    int unk24;
    int unk28;
    void Reset();
    void FUN_00424690(const char* key, const char* value);
};

extern const char* PTR_DAT_00bf13ac;

// Builds a FESL connect request ("PROT", "PROD", "VERS", "PLAT", "LOCALE", "SDKVERSION").
// FUNCTION: 0x00428C30
void __stdcall FUN_00428C30(FeslBuf* __restrict buf, const char* prod, const char* vers, const char* plat, const char* locale, const char* sdk)
{
    buf->Reset();
    buf->unk18 = 0x434f4e4e;
    buf->unk28 = 3;
    buf->FUN_00424690("PROT", PTR_DAT_00bf13ac);
    buf->FUN_00424690("PROD", prod);
    buf->FUN_00424690("VERS", vers);
    if (plat && strlen(plat) != 0)
        buf->FUN_00424690("PLAT", plat);
    buf->FUN_00424690("LOCALE", locale);
    buf->FUN_00424690("SDKVERSION", sdk);
}
