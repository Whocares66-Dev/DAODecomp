#include <stdio.h>

struct FeslBuf {
    int unk0, unk4, unk8;
    char* cur;
    int unk10, unk14;
    int unk18;
    int pad[16];
    void Reset();
    void FUN_00424580(const char* name, int value);
    void FUN_00424690(const char* name, const char* value);
};

extern char* DAT_00BF14FC;

// Builds a FESL request: TXN, name, maxSuggestions and a keywords.N list.
// FUNCTION: 0x0042A8D0
void __stdcall FUN_0042A8D0(FeslBuf* buf, const char* name, const char** keywords, int count, int maxSuggestions)
{
    int keybuf[8];
    char* key = (char*)keybuf;
    char* txn = DAT_00BF14FC;
    buf->Reset();
    buf->unk18 = 0x61636374;
    buf->FUN_00424690("TXN", txn);
    buf->FUN_00424690("name", name);
    buf->FUN_00424580("maxSuggestions", maxSuggestions);
    for (int i = 0; i < count; i++) {
        sprintf(key, "keywords.%d", i);
        buf->FUN_00424690(key, keywords[i]);
    }
    buf->FUN_00424580("keywords.[]", count);
}
