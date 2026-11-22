// Declare the separately compiled pointer assignment alongside the header string operations.
#define substr &operator=(const wchar_t*); basic_string substr
#include "ECResMan/ResourceSource.h"
#undef substr


namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused);
    virtual void* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int pad[5];
};
}

namespace ECResMan {

class ErfSource : public ResourceSource {
public:
    ErfSource();
    virtual ~ErfSource();
    virtual bool Empty(bool a, bool b);
    virtual void vf24();
    virtual void vf28();

    unsigned char sourceTail[0xb8 - sizeof(ResourceSource)];
    void* file;
    int pad2[(0xd0 - 0xbc) / 4];
};

class RIMSource : public ErfSource, public Multithreading::Task {
public:
    RIMSource(void* path, int priority, unsigned char flag);
    virtual ~RIMSource();
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate);
    virtual bool Add(void* name, unsigned int size);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual int GetSortRank();
    virtual int Execute(float dt);

    int unkE8[8];
    unsigned int unpackedSize;
    unsigned short unk10C;
    unsigned char unk10E;
    unsigned char unk10F;
    unsigned char unk110;
    unsigned char unk111;
    int unk114;
    int unk118;
};
}

// FUNCTION: 0x004CE270
ECResMan::RIMSource::RIMSource(void* path, int prio, unsigned char flg)
    : ErfSource(), Multithreading::Task(3)
{
    name = (const wchar_t*)path;
    unk114 = -1;
    unk118 = -1;
    priority = prio;
    flag6a = flg;
    unkE8[0] = 0;
    unkE8[1] = 0;
    unkE8[2] = 0;
    unkE8[3] = 0;
    unkE8[4] = 0;
    unkE8[5] = 0;
    unkE8[6] = 0;
    unkE8[7] = 0;
    unpackedSize = 0;
    unk10C = 0;
    unk10E = 1;
    unk10F = 0;
    unk110 = 0;
    unk111 = 1;
    file = 0;
    open = true;
}






