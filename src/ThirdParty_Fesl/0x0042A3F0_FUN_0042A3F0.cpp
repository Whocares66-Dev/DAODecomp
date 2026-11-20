#include <string.h>

class TagFieldOwner {
public:
    int FUN_0041FC40(const char* key);
};

namespace DirtySDK {
    void __cdecl TagFieldGetString(int field, char* out, int capacity, const char* fallback);
}

struct FeslEntry {
    int unk0;
    const char* unk4;
};

extern FeslEntry* DAT_00BF1008[];

static __forceinline bool ReadTxn(TagFieldOwner* owner, int* buffer)
{
    int field = owner->FUN_0041FC40("TXN");
    if (field) {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<char*>(buffer), 32, "");
        return true;
    }
    return false;
}

// Finds the entry whose name matches the TXN field.
// FUNCTION: 0x0042A3F0
FeslEntry* __stdcall FUN_0042A3F0(TagFieldOwner* owner)
{
    int buffer[8];
    if (!ReadTxn(owner, buffer))
        return 0;

    FeslEntry** entry = DAT_00BF1008;
    while (*entry) {
        if (strcmp((*entry)->unk4, reinterpret_cast<char*>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}
