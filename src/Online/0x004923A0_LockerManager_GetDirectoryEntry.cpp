#include <string.h>
#include "ECBase/ECString.h"

// Preserve the original wide-buffer stack protection classification while using
// the verified ECString declaration for construction, conversion and cleanup.
struct DirectoryString {
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
    __forceinline ECBase::ECString& value() { return *(ECBase::ECString*)storage; }
    __forceinline DirectoryString() { value().ECString::ECString(); }
    __forceinline DirectoryString(const char* text) { value().ECString::ECString(text); }
    __forceinline ~DirectoryString() { value().~ECString(); }
    __forceinline ECBase::PoolCharString ToNarrow() { return value().ToNarrow(); }
};

void* FUN_00A1D9B0(int v);

struct DirectoryEntry {
    char unk0[0x80];
    char unk80[0x80];
    char unk100[0x40];
    char unk140[0x10];
    char unk150[0x14];
    char unk164[0x14];
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
};

class LockerManager {
public:
    char pad0[0x20];
    int unk20;

    DirectoryEntry GetDirectoryEntry(ECBase::ECString* name);
};

// FUNCTION: 0x004923A0
DirectoryEntry LockerManager::GetDirectoryEntry(ECBase::ECString* name)
{
    char* obj = (char*)FUN_00A1D9B0(unk20);
    if (obj != 0 && *(int*)(obj + 0x60) > 0) {
        char* entryPtr = obj + 0x70;
        for (int i = 0; i < *(int*)(obj + 0x60); ++i) {
            {
                DirectoryString s(entryPtr + 0x150);
                DirectoryString cmp;
                cmp.value().AssignUtf8(entryPtr);
                if (cmp.value().EqualsNoCase(name)) {
                    return *(DirectoryEntry*)(obj + 0x70 + i * 0x194);
                }
            }
            entryPtr += 0x194;
        }
    }

    DirectoryString empty("");
    DirectoryEntry result;
    result.unk178 = 0;
    result.unk180 = 0;
    result.unk17c = 0;
    result.unk184 = 0;
    result.unk188 = 0;
    strncpy(result.unk80, empty.ToNarrow().c_str(), 0x80);
    strncpy(result.unk164, empty.ToNarrow().c_str(), 0x14);
    strncpy(result.unk100, empty.ToNarrow().c_str(), 0x40);
    strncpy(result.unk150, empty.ToNarrow().c_str(), 0x14);
    strncpy(result.unk0, empty.ToNarrow().c_str(), 0x80);
    strncpy(result.unk140, empty.ToNarrow().c_str(), 0x10);
    return result;
}
