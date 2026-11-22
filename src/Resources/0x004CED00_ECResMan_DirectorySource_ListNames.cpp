#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> class ECDynArray {
public:
    static char s_default;
};
class ECString;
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
