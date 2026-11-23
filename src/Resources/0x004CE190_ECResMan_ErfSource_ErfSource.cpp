#include "ECBase/ECString.h"
#include <vector>

template<> std::vector<int>::vector(size_type);
template<> std::vector<int>::~vector();

class Resource;
class String;
namespace ECResMan {
class NameList;

// This constructor takes the engine pool string, including its literal temporary.
class ResourceSource {
public:
    ResourceSource(const ECBase::ECString&, int, unsigned char);
    virtual ~ResourceSource();
    virtual bool RequestRead(Resource*, unsigned int, unsigned int, bool) = 0;
    virtual void* Find(void*);
    virtual bool Empty(bool, bool) = 0;
    virtual bool Add(void*, unsigned int) = 0;
    virtual bool ListNames(NameList*, String*, unsigned char, unsigned int);
    virtual bool Decrypt(void*, unsigned int);
    virtual void Close();
    virtual int GetSortRank() = 0;

    ECBase::ECString name;
    int unk20[27];
};
}

namespace ECResMan {

class ErfSource : public ResourceSource {
public:
    ErfSource();
    virtual ~ErfSource();
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual int GetSortRank();

    int unk8C;
    int unk90;
    int unk94;
    char pad1[0x10];
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    void* file;
    std::vector<int> resources;
};

}

// FUNCTION: 0x004CE190
ECResMan::ErfSource::ErfSource()
    : ResourceSource(L"", 0, false),
      unk8C(0), unk90(0), unk94(0), unkA8(0), unkB0(0), unkB4(0), resources(0)
{
}


