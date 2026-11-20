#include <string.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); };
namespace DirtySDK { void __cdecl TagFieldGetString(int, char*, int, const char*); }
struct FeslEntry { int unk0; const char* unk4; };
extern FeslEntry* PTR_DAT_00bf1120[];
__forceinline bool ReadTxn(TagFieldOwner* owner, int* buffer) {
    int field = owner->FUN_0041FC40("TXN");
    if (field) { DirtySDK::TagFieldGetString(field,(char*)buffer,32,""); return true; }
    return false;
}
// Finds an entry whose name matches the TXN field.
// FUNCTION: 0x00426E50
FeslEntry* __stdcall FUN_00426E50(TagFieldOwner* owner) {
 int buffer[8];
 if (!ReadTxn(owner,buffer)) return 0;
 FeslEntry** entry = PTR_DAT_00bf1120;
    while (*entry) {
        if (strcmp((*entry)->unk4, (char*)buffer) == 0) return *entry;
        ++entry;
    }
    return 0;
}
