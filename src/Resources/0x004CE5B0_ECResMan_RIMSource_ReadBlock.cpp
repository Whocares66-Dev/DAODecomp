#include "ECFileAccess/FileAccess.h"

namespace stdext {
template<class K, class V>
struct hash_map {
    int pad[3];
    unsigned int count;
    __forceinline unsigned int size() const { return count; }
    V& operator[](const K& key);
};
}

namespace Stub {
void NoOp(int a);
}

namespace ECMemory {
void PushPoolId(unsigned int id);
void PopPoolId(unsigned int id);
}

void* operator_new(unsigned int size);
void operator_delete(void* p);

extern unsigned char DAT_00AF0460;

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

namespace ECResMan {
struct RIMEntry {
    int pad[10];
    int field28;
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
    stdext::hash_map<std::wstring*, RIMEntry*> entries;
    int pad0[(0x60 - 0x30) / 4];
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

    bool ReadBlock();

    void* ptrE8;
    void* ptrEC;
    std::wstring* wstrArr;
    Multithreading::Task* objF4;
    int unkF8;
    int unkFC;
    int unk100;
    int unk104;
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

// FUNCTION: 0x004CE5B0
bool ECResMan::RIMSource::ReadBlock()
{
    if (file == 0) {
        return false;
    }
    stdext::hash_map<std::wstring*, RIMEntry*>* __restrict map = &entries;
    unsigned int count = map->size();
    bool ok = true;
    std::wstring* key;
    if (unk100 == 0) {
        unk100 = count * 0x48 + 0x20;
        if (count > 0 && wstrArr != 0) {
            key = wstrArr;
            RIMEntry* e = (*map)[key];
            if (e) unk100 = e->field28;
        }
    }
    int off = unk100;
    unsigned int sz = file->Size();
    unk104 = sz - off;
    file->Seek(DAT_00AF0460, off, 0);
    if (unpackedSize > 0) {
        Stub::NoOp(3);
        ptrEC = operator_new(unk104);
        Stub::NoOp(3);
    } else {
        if ((unk10C & 0x10) == 0) {
            if (unk114 != -1) {
                ECMemory::PushPoolId(unk114);
                ptrEC = operator_new(unk104);
                ECMemory::PopPoolId(unk114);
            } else {
                ptrEC = operator_new(unk104);
            }
        } else {
            if (unk118 != -1) {
                ECMemory::PushPoolId(unk118);
                ptrEC = operator_new(unk104);
                ECMemory::PopPoolId(unk118);
            } else {
                ptrEC = operator_new(unk104);
            }
        }
    }
    if (ptrEC != 0) {
        unsigned int r = file->Read(ptrEC, unk104, 1);
        if (r != (unsigned int)unk104) {
            operator_delete(ptrEC);
            ptrEC = 0;
            ok = false;
        }
    } else {
        ok = false;
    }
    if (file != 0) {
        delete file;
    }
    file = 0;
    return ok;
}
