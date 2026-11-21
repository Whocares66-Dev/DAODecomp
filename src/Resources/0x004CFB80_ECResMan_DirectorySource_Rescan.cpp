#include <hash_map>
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
    void NoOp_4(void* name);
    bool ReleaseSource(void* param_1);
    void UnregisterRimsOfSource(void* source);
};

ResMan* __cdecl Manager();

struct DirEntry {
    char pad[0x1c];
};

class ResourceMap : public stdext::hash_map<void*, void*> {
public:
    typedef std::pair<iterator, bool> Position;
    __forceinline Position FirstPosition() {
        return Position(begin(), true);
    }
    __forceinline void* const& NextKey(Position& p) {
        Position old(p.first, p.second);
        if (p.second) {
            ++p.first;
            if (p.first == end())
                p.second = false;
            return old.first->first;
        }
        return unk28;
    }
    void* unk28;
    void* unk2C;
};

class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool ListNames(void* out, void* type, unsigned char loaded, void* without);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();
    char pad0[0x1C];
    ResourceMap map20;
    char pad50[0x8C - 0x50];
};

class DirectorySource : public ResourceSource {
public:
    virtual bool Remove(void* name);
    char pad8C[0x98 - 0x8C];
    DirEntry* first98;
    DirEntry* last9C;
    void ReleaseChildren();
    bool Scan(void* skip);
    void Rescan();
};
}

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

// FUNCTION: 0x004CFB80
void ECResMan::DirectorySource::Rescan()
{
    ReleaseChildren();
    if (!map20.empty()) {
        ResourceMap::Position pos = map20.FirstPosition();
        do {
            void* name = map20.NextKey(pos);
            Manager()->NoOp_4(name);
            Remove(name);
        } while (pos.second);
    }
    Scan(0);
}
