#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
// The original keeps these string lifetime operations out of line; size() stays inline.
template __declspec(noinline) std::basic_string<wchar_t>::basic_string(const std::wstring&);
template __declspec(noinline) std::basic_string<wchar_t>::~basic_string();

namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int pad[5];
};
}

namespace ECResMan {
class ErfSource : public ResourceSource {
public:
    virtual ~ErfSource();
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual int GetSortRank();
    virtual void vf24();
    virtual void vf28();

    char pad8C[0xb8 - 0x8c];
    void* file;
    int pad2[(0xd0 - 0xbc) / 4];
};

class RIMSource : public ErfSource, public Multithreading::Task {
public:
    virtual ~RIMSource();
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate);
    virtual bool Add(void* name, unsigned int size);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual int GetSortRank();
    virtual int Execute(float dt);

    void SetManagerState(int status);

    int unkE8[8];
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

class ResMan {
public:
    void NotifySourceListeners(int event, void* source);
    bool ReleaseRim(void* name);
};
}

namespace ECResMan {
ResMan* __cdecl Manager();
void __cdecl GpuRimName(void* name);
}

// FUNCTION: 0x004CCB00
void ECResMan::RIMSource::Close()

{
    if (Lock(false)) {
        SetManagerState(3);
        Manager()->NotifySourceListeners(0, this);
        if ((unk10C & 0x10) == 0) {
            std::wstring local(name);
            GpuRimName(&local);
            if (local.size() != 0) {
                Manager()->ReleaseRim(&local);
            }
        }
        closed = true;
        ErfSource::Close();
        Unlock();
    }
}
