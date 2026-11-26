#include "Resource.h"
#include <string>
#include <vector>

namespace ECResMan {

struct Pair {
    int first;
    int second;
};

struct InsertResult {
    int iter0;
    int iter1;
    bool ok;
};

class ResourceMap {
public:
    bool Add(const int& key, const int& val);
    InsertResult FUN_004CDB50(const Pair& p);
};

}

namespace ECResMan {
class DirectorySource {
public:
    DirectorySource(void* name, unsigned char subfolders, int priority, void* skip, unsigned char watch, int baseArg);
    static void* __stdcall CreateLoose(void* name, int priority, void* skip, unsigned char watch, int baseArg);
    char pad0[0xC4];
};
}

namespace ECResMan {

class Cipher {
public:
    virtual int vf00(void* p, unsigned int n, unsigned char* out) = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual int vf18(void* bytes, unsigned int size, unsigned int* count, unsigned char* out) = 0;
};

class ErfSource {
public:
    bool Decrypt(void* bytes, unsigned int size);
    char pad0[0xa8];
    Cipher* cipher;
    int unkAC;
    int key[2];
};

}

#pragma auto_inline(off)
#pragma auto_inline(on)


class ResourceArray {
public:
    std::vector<Resource> vec;
    void Clear(bool destroy);
};


#pragma inline_depth(5)

// From src/Resources/0x004D0030_ECResMan_ResourceMap_Add.cpp
// FUNCTION: 0x004D0030
bool ECResMan::ResourceMap::Add(const int& key, const int& val)
{
    Pair p;
    p.first = key;
    p.second = val;
    return FUN_004CDB50(p).ok;
}

// From src/Resources/0x004D00C0_ECResMan_DirectorySource_CreateLoose.cpp
// FUNCTION: 0x004D00C0
void* __stdcall ECResMan::DirectorySource::CreateLoose(void* name, int priority, void* skip, unsigned char watch, int baseArg)
{
    return new DirectorySource(name, 0, priority, 0, watch, baseArg);
}

// From src/Resources/0x004D0790_ECResMan_ErfSource_Decrypt.cpp
// FUNCTION: 0x004D0790
bool ECResMan::ErfSource::Decrypt(void* bytes, unsigned int size)
{
    if (cipher != 0) {
        unsigned char flag;
        unsigned int count;
        if (!cipher->vf00(key, 8, &flag))
            return false;
        count = 0;
        cipher->vf18(bytes, size, &count, &flag);
        if (count != size)
            return false;
    }
    return true;
}

// From src/Resources/0x004D0C80_ResourceArray_Clear.cpp
// FUNCTION: 0x004D0C80
void ResourceArray::Clear(bool destroy)
{
    if (destroy) {
        vec.erase(vec.begin(), vec.end());
        std::vector<Resource>().swap(vec);
        return;
    }
    if (!vec.empty()) {
        vec.resize(0);
    }
}
