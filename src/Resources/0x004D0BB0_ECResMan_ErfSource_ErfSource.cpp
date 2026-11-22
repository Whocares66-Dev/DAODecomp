#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
namespace ECResMan {

class FileAccess {
public:
    virtual ~FileAccess();
};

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

struct Resource {
    int unk[1];
};

}

namespace std {
template<> void vector<ECResMan::Resource>::_Tidy();
}

namespace ECResMan {

class ErfSource : public ResourceSource {
public:
    virtual ~ErfSource();
    virtual bool RequestRead(::Resource*, unsigned int, unsigned int, bool);
    virtual bool Empty(bool, bool);
    virtual bool Add(void*, unsigned int);
    bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual int GetSortRank();
    int pad8C[7];
    Cipher* cipher;
    int unkAC;
    int key[2];
    FileAccess* file;
    std::vector<Resource> resources;
};

}

// FUNCTION: 0x004D0BB0
ECResMan::ErfSource::~ErfSource()
{
    if (file != 0) {
        delete file;
        file = 0;
    }
    if (cipher != 0) {
        delete cipher;
        cipher = 0;
    }
}
