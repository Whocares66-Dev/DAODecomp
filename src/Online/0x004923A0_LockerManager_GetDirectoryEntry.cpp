#include <string.h>

namespace std {
class string {
public:
    int unk0;
    union {
        char buf[16];
        char* ptr;
    } storage;
    unsigned int size;
    unsigned int capacity;

    ~string() {
        if (capacity >= 0x10) {
            operator delete(storage.ptr);
        }
        size = 0;
        capacity = 0xf;
        storage.buf[0] = 0;
    }
    const char* c_str() const {
        return capacity >= 0x10 ? storage.ptr : storage.buf;
    }
};

class wstring {
public:
    int hdr[3];
    wchar_t buf[8];
    wstring();
    wstring(const char* text);
    ~wstring();
    std::string FUN_004C3AE0();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    void AssignUtf8(const char* text);
    bool EqualsNoCase(ECString* other);
};
}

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
                std::wstring s(entryPtr + 0x150);
                ECBase::ECString cmp;
                cmp.AssignUtf8(entryPtr);
                if (cmp.EqualsNoCase(name)) {
                    return *(DirectoryEntry*)(obj + 0x70 + i * 0x194);
                }
            }
            entryPtr += 0x194;
        }
    }

    std::wstring empty("");
    DirectoryEntry result;
    result.unk178 = 0;
    result.unk180 = 0;
    result.unk17c = 0;
    result.unk184 = 0;
    result.unk188 = 0;
    strncpy(result.unk80, empty.FUN_004C3AE0().c_str(), 0x80);
    strncpy(result.unk164, empty.FUN_004C3AE0().c_str(), 0x14);
    strncpy(result.unk100, empty.FUN_004C3AE0().c_str(), 0x40);
    strncpy(result.unk150, empty.FUN_004C3AE0().c_str(), 0x14);
    strncpy(result.unk0, empty.FUN_004C3AE0().c_str(), 0x80);
    strncpy(result.unk140, empty.FUN_004C3AE0().c_str(), 0x10);
    return result;
}
