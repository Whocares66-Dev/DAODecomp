// Candidate for 0x004D19D0 ECResMan::ErfSource::ErfSource.

#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
// Isolate the older FileAccess header's legacy string stand-in.
#define wstring FileAccessWString
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#undef wstring

namespace std {
template<> vector<int>::vector(size_type);
template<> vector<int>::~vector();
}

class EclipseGame {
public:
    static EclipseGame* Get();
    class OnlineFeatures* GetOnlineFeatures();
};

class OnlineFeatures {
public:
    bool UnlockErfSource(void* erfSource);
};

namespace ECResMan {

class ErfSource : public ResourceSource {
public:
    ErfSource(void* name, unsigned int arg2, unsigned int arg3);
    virtual ~ErfSource();
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual int GetSortRank();
    bool OpenFile();
    bool ReadHeader(unsigned int* outCount, unsigned int* outUnused, unsigned short* outFlags);
    bool ReadDirectory(unsigned int count, ECBase::ECString* entries);

    int unk8C;
    int unk90;
    int unk94;
    char pad1[0x10];
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    ECFileAccess::FileAccess* file;
    std::vector<int> resources;
};

}

// FUNCTION: 0x004D19D0
ECResMan::ErfSource::ErfSource(void* name, unsigned int arg2, unsigned int arg3)
    : ResourceSource(*(const ECBase::ECString*)name, arg2, (unsigned char)arg3),
      unk8C(0), unk90(0), unk94(0), unkA8(0), unkB0(0), unkB4(0), resources(0)
{
    if (OpenFile() == 1) {
        arg3 = 0;
        arg2 = 0;
        name = 0;
        if (ReadHeader(&arg3, &arg2, (unsigned short*)&name) == 1 && arg2 == 0) {
            if (unk90 != 0) {
                if (EclipseGame::Get() != 0) {
                    if (EclipseGame::Get()->GetOnlineFeatures()->UnlockErfSource(this)) {
                        if (ReadDirectory(arg3, 0) == 1)
                            open = true;
                    } else {
                        open = true;
                    }
                }
            } else {
                if (ReadDirectory(arg3, 0) == 1)
                    open = true;
            }
        }
        if (open)
            return;
    }
    if (file != 0) {
        delete file;
        file = 0;
    }
}
