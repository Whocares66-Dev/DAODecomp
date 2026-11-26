#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"

namespace Stub {
void NoOp(int x);
}
namespace Compression {
bool ZlibUncompress(void* source, unsigned int sourceLength, void* dest, unsigned int* destLength);
}

namespace ECResMan {
struct RIMSource {
    int pad0[0xe8 / 4];
    void* ptrE8;
    void* ptrEC;
    int pad1[(0x104 - 0xf0) / 4];
    unsigned int unk104;
    unsigned int unpackedSize;
    unsigned char unk10C;
    bool Inflate();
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
Entry* CopyBackward(Entry* first, Entry* last, Entry* dest);
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static char s_default;
};
class ECString;
}

namespace ECResMan {

ResMan* __cdecl Manager();

struct DirEntry {
    char pad[0x1c];
};

class DirectorySource {
public:
    char pad0[0x98];
    DirEntry* first98;
    DirEntry* last9C;
    void ReleaseChildren();
};
}

// From src/Resources/0x004CC370_ECResMan_RIMSource_Inflate.cpp
// FUNCTION: 0x004CC370
bool ECResMan::RIMSource::Inflate()
{
    unsigned int size = unpackedSize;
    unsigned int* destLength = &unpackedSize;
    bool ok = true;
    if (size == 0) {
        ptrE8 = ptrEC;
    } else {
    void* dest;
    if ((unk10C & 0x10) == 0) {
        dest = ::operator new(size);
    } else {
        Stub::NoOp(3);
        dest = ::operator new(*destLength);
        Stub::NoOp(3);
    }
    if (dest != 0) {
        if (Compression::ZlibUncompress(ptrEC, unk104, dest, destLength)) {
            ptrE8 = dest;
        } else {
            ::operator delete(dest);
            ok = false;
        }
    } else {
        ok = false;
    }
    ::operator delete(ptrEC);
    }
    ptrEC = 0;
    return ok;
}

// From src/Resources/0x004CC520_ResourceArray_CopyBackward.cpp
// FUNCTION: 0x004CC520
ResourceArray::Entry* ResourceArray::CopyBackward(Entry* first, Entry* last, Entry* dest)
{
    if (first != last) {
    do {
        last = last - 1;
        dest = dest - 1;
        dest->name = last->name;
        dest->unk1C = last->unk1C;
        dest->unk20 = last->unk20;
        dest->unk24 = last->unk24;
        dest->unk28 = last->unk28;
        dest->unk2C = last->unk2C;
        dest->unk30 = last->unk30;
        dest->unk34 = last->unk34;
        dest->unk38 = last->unk38;
        dest->unk3A = last->unk3A;
        dest->unk3B = last->unk3B;
        dest->unk3C = last->unk3C;
        dest->unk3D = last->unk3D;
    } while (last != first);
    }
    return dest;
}

// From src/Resources/0x004CEDF0_ECResMan_DirectorySource_ReleaseChildren.cpp
// FUNCTION: 0x004CEDF0
void ECResMan::DirectorySource::ReleaseChildren()
{
    unsigned int count = (first98 == 0) ? 0 : (unsigned int)(last9C - first98);
    for (unsigned int i = 0; i < count; ++i) {
        ECResMan::DirEntry* p;
        if (first98 == 0 || i >= (unsigned int)(last9C - first98)) {
            p = (DirEntry*)&ECBase::ECDynArray<ECBase::ECString>::s_default;
        } else {
            p = (*(DirEntry* volatile*)&first98) + i;
        }
        Manager()->ReleaseSource(p);
    }
    Manager()->UnregisterRimsOfSource(this);
}
