namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wchar_t* s);
};
}

namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused);
    virtual void* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int unk4;
    void* unk8;
    int unkC;
    int unk10;
    int unk14;
};

class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, void* task);
};
}

namespace ECResMan {
class ReadRequest {
public:
    int pad[10];
    ReadRequest(void* resource);
};

class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool ListNames(void* names, void* type, unsigned char loaded, unsigned int unread);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();

    void AddReference();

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
    virtual bool Empty(bool a, bool b);
    virtual void vf24();
    virtual void vf28();

    void* file;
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

    bool StartLoad(bool noPendingUser, void* continuationTask, void* continuationStatus);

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

// FUNCTION: 0x004CC5A0
bool ECResMan::RIMSource::StartLoad(bool noPendingUser, void* continuationTask, void* continuationStatus)
{
    AddReference();
    unk10E = 1;
    unkC = 3;
    if (!noPendingUser) {
        int n = unk4;
        unk4 = n + 1;
    }
    unkE8[3] = (int)continuationTask;
    unkE8[4] = (int)continuationStatus;
    if (unk8 == 0) {
        unk8 = new ReadRequest(0);
        unk110 = 1;
    }
    Multithreading::Task* waiter = this;
    return Multithreading::ThreadManager::Get()->QueueTask(waiter, unk8);
}
