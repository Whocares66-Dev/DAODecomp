namespace ECBase {
template<class T> class ECDynArray {
public:
    static char s_default;
};
class ECString;
}

namespace ECResMan {
class ResMan {
public:
    bool ReleaseSource(void* param_1);
    void UnregisterRimsOfSource(void* source);
};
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
