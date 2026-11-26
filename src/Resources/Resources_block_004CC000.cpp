#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

namespace ECResMan {


struct RIMSource : ResourceSource {
    bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
};
}

namespace ResourceArray {
struct Entry {
        ECBase::ECString name;
        int unk1C;
        int unk20;
        int unk24;
        int unk28;
        int unk2C;
        int unk30;
        int unk34;
        unsigned short unk38;
        unsigned char unk3A;
        unsigned char unk3B;
        unsigned char unk3C;
        unsigned char unk3D;
        char pad3E[2];
    };
Entry* Copy(Entry* first, Entry* last, Entry* dest);
}

extern char g_emptyString;

namespace ECResMan {
struct DirEntry {
    char pad[0x1c];
};

class ResMan {
public:
    bool ListNames(void* out, void* a, void* type, unsigned int b, void* c);
};
ResMan* __cdecl Manager();

class DirectorySource : public ResourceSource {
public:
    char pad0[0x98 - sizeof(ResourceSource)];
    DirEntry* first98;
    DirEntry* last9C;
    char pad1[0x20];
    unsigned char field0xC0;
    bool ListNames(NameList* out, String* type, unsigned char loaded, unsigned int without);
};
}

// From src/Resources/0x004CC1B0_ECResMan_RIMSource_RequestRead.cpp
// FUNCTION: 0x004CC1B0
bool ECResMan::RIMSource::RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate)
{
    bool result = false;
    if (Lock(false)) {
        if (!closed && open) {
            result = true;
        }
        Unlock();
    }
    return result;
}

// From src/Resources/0x004CC4A0_ResourceArray_Copy.cpp
// FUNCTION: 0x004CC4A0
ResourceArray::Entry* ResourceArray::Copy(Entry* first, Entry* last, Entry* dest)
{
    while (first != last) {
        dest->name = first->name;
        dest->unk1C = first->unk1C;
        dest->unk20 = first->unk20;
        dest->unk24 = first->unk24;
        dest->unk28 = first->unk28;
        dest->unk2C = first->unk2C;
        dest->unk30 = first->unk30;
        dest->unk34 = first->unk34;
        dest->unk38 = first->unk38;
        dest->unk3A = first->unk3A;
        dest->unk3B = first->unk3B;
        dest->unk3C = first->unk3C;
        dest->unk3D = first->unk3D;
        first = first + 1;
        dest = dest + 1;
    }
    return dest;
}

// From src/Resources/0x004CED00_ECResMan_DirectorySource_ListNames.cpp
// FUNCTION: 0x004CED00
bool ECResMan::DirectorySource::ListNames(NameList* out, String* type, unsigned char loaded, unsigned int without)
{
    bool ok = true;
    if ((unsigned char)without == ok && field0xC0 == ok) {
        without = (first98 == 0) ? 0 : (unsigned int)(last9C - first98);
        unsigned int i = 0;
        for (; ok == true && i < without; ) {
            ECResMan::DirEntry* p;
            if (first98 == 0 || i >= (unsigned int)(last9C - first98)) {
                p = (DirEntry*)&ECBase::ECDynArray<ECBase::ECString>::s_default;
            } else {
                p = (*(DirEntry* volatile*)&first98) + i;
            }
            ok &= Manager()->ListNames(out, p, type, *reinterpret_cast<unsigned int*>(&loaded), &g_emptyString);
            ++i;
        }
    }
    if (ok == true) {
        return ResourceSource::ListNames(out, type, loaded, 0);
    }
    return ok;
}
