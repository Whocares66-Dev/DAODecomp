#include "ECBase/ECString.h"
namespace ECResMan {
class ResourceMap {
public:
    void* Find(void* key);
};

class DirectorySource {
public:
    virtual ~DirectorySource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool ListNames(void* out, void* type, unsigned char loaded, void* without);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();
    virtual bool Remove(void* name);
    char pad0[0x1C];
    ResourceMap map20;
};
}

// FUNCTION: 0x004CF010
void* ECResMan::DirectorySource::Find(void* name)
{
    ECBase::ECString s;
    ECBase::ECString* keyp;
    ((ECBase::ECString*)name)->ToLowerAscii(s);
    keyp = &s;
    void** slot = (void**)map20.Find(&keyp);
    void* result = *slot;
    if (result != 0 && *((unsigned char*)result + 0x3a) != 0) {
        result = 0;
    }
    return result;
}
