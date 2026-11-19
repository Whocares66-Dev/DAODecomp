namespace std {
struct wstring {
    char bytes[0x1c];
    wstring(const wstring& other);
    ~wstring();
};
}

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

    bool Lock(bool block);
    bool Unlock();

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
    virtual void Empty();
    virtual void Add();
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();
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
            if (*(int*)&local.bytes[0x14] != 0) {
                Manager()->ReleaseRim(&local);
            }
        }
        closed = true;
        ErfSource::Close();
        Unlock();
    }
}
