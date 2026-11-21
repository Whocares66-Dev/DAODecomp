#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Multithreading {


class Task {
public:
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int unk4;
    void* unk8;
    int unkC;
    int unk10;
    int unk14;
};
}

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
};
}

namespace ECResMan {
class Unknown {
public:
    virtual ~Unknown();
};

class ReadRequest {
public:
    int pad0[2];
    Multithreading::Mutex mutex;
};

class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate) = 0;
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b) = 0;
    virtual bool Add(void* name, unsigned int size) = 0;
    virtual bool ListNames(void* names, void* type, unsigned char loaded, unsigned int unread);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank() = 0;

    std::wstring name;
    int pad0[(0x60 - 0x20) / 4];
    int priority;
    int pad3;
    bool closed;
    bool open;
    unsigned char flag6a;
    unsigned char pad6b;
    int pad1[(0xb8 - 0x6c) / 4];
};

class ErfSource : public ResourceSource {
public:
    virtual ~ErfSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();
    virtual void vf24();
    virtual void vf28();

    ECFileAccess::FileAccess* file;
    int pad2[(0xd0 - 0xbc) / 4];
};

class RIMSource : public ErfSource, public Multithreading::Task {
public:
    virtual ~RIMSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual bool Add(void* name, unsigned int size);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();
    virtual int Execute(float dt);

    void SetManagerState(int status);

    void* ptrE8;
    void* ptrEC;
    std::wstring* wstrArr;
    Multithreading::Task* objF4;
    int pad4[(0x108 - 0xf8) / 4];
    unsigned int unpackedSize;
    unsigned char unk10C;
    unsigned char unk10D;
    unsigned char unk10E;
    unsigned char unk10F;
    unsigned char unk110;
    unsigned char unk111;
    int unk114;
    int unk118;
};
}

// FUNCTION: 0x004CC9A0
ECResMan::RIMSource::~RIMSource()
{
    if (ptrE8 != 0) {
        ::operator delete(ptrE8);
        ptrE8 = 0;
    }
    if (ptrEC != 0) {
        ::operator delete(ptrEC);
        ptrEC = 0;
    }
    if (wstrArr != 0) {
        delete[] wstrArr;
        wstrArr = 0;
    }
    if (objF4 != 0) {
        delete objF4;
        objF4 = 0;
    }
    if (unk110 == 1) {
        ECResMan::ReadRequest* req = (ECResMan::ReadRequest*)unk8;
        if (req != 0) {
            req->mutex.~Mutex();
            ::operator delete(req);
            unk8 = 0;
        }
    }
    if (file != 0) {
        delete file;
        file = 0;
    }
    SetManagerState(0);
}
