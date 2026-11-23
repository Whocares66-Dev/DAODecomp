#include "ECResMan/ResourceSource.h"

namespace ECResMan {
class DirectorySource : public ResourceSource {
public:
    virtual bool Remove(void* name);
    virtual ~DirectorySource();
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate);
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool ListNames(NameList* out, String* type, unsigned char loaded, unsigned int without);
    virtual int GetSortRank();
    void ReleaseChildren();
    int unk8C;
    ResourceSource* child90;
    std::vector<ECBase::ECString> list94;
    ECBase::ECString folder;
};
}

// FUNCTION: 0x004CF110
ECResMan::DirectorySource::~DirectorySource()
{
    ReleaseChildren();
    if (child90 != 0) {
        delete child90;
        child90 = 0;
    }
}
