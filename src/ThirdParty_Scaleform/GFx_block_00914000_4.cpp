
struct Vt {
    void (__fastcall *addref)(void* self);
    void (__fastcall *release)(void* self, int flag);
};

struct Obj {
    int unk0;
    int unk4;
    Vt* vt;
    int unkC;
    unsigned hash;
};

__forceinline unsigned GetHash(Obj** p) { return (*p)->hash; }

struct Hdr {
    int unk0;
    unsigned mask;
    int unk8;
    int unkC;
};

struct Table {
    Hdr* data;
    int Find(Obj** p, int key);
    void FUN_00914F10(Obj** p, unsigned h);
    void FUN_009155A0(Obj** p);
};

// Replaces the entry for *p in the hash table, or adds a new one.

struct GMemory {
    static void* __stdcall Alloc(unsigned size);
};

// Stand-in for the unnamed owner; prepends an allocation header to its chain.
struct FUN_00917220 {
    int unk0;
    int unk4;
    unsigned* head;
    unsigned* Add(unsigned size);
};

class GMutex { public: void Lock(); void Unlock(); };
class GWaitCondition { public: void NotifyAll(); };
struct FUN_009172A0_context { int pad[32]; GMutex mutex; int pad2[6]; GWaitCondition condition; };

class GLock {
public:
    int unk0, unk4;
    void* volatile unk8;
    int unkC, unk10;
    void Lock();
    void Unlock();
};

class FUN_00917850_Class {
public:
    int pad0[57];
    GLock lock;
    int padF8[3];
    int* entries;
    unsigned int count;
    bool Get(int* out, unsigned int index);
};

// Reads a two-word indexed entry while holding the object's lock.

// From src/ThirdParty_Scaleform/0x009155A0_FUN_009155A0.cpp
// FUNCTION: 0x009155A0
void Table::FUN_009155A0(Obj** p) {
    Obj* o = *p;
    unsigned h = GetHash(p);
    Hdr* d = data;
    if (d) {
        int i = Find(p, d->mask & h);
        if (i >= 0) {
            Obj** slot = (Obj**)((char*)d + 0x10 + i * 12);
            Obj* q = o;
            if (q) q->vt->addref(q);
            if (*slot) (*slot)->vt->release(*slot, 0);
            *slot = *p;
            return;
        }
    }
    FUN_00914F10(p, h);
}

// From src/ThirdParty_Scaleform/0x00917220_FUN_00917220.cpp
// FUNCTION: 0x00917220
unsigned* FUN_00917220::Add(unsigned size)
{
    unsigned* node = (unsigned*)GMemory::Alloc(size + 4);
    if (!node)
        return 0;
    *node = (unsigned)head;
    head = node;
    return node + 1;
}

// From src/ThirdParty_Scaleform/0x009172A0_FUN_009172A0.cpp
// FUNCTION: 0x009172A0
void __fastcall FUN_009172A0(FUN_009172A0_context* self) {
    self->mutex.Lock();
    self->condition.NotifyAll();
    self->mutex.Unlock();
}

// From src/ThirdParty_Scaleform/0x00917850_FUN_00917850.cpp
// FUNCTION: 0x00917850
bool FUN_00917850_Class::Get(int* out, unsigned int index) {
    lock.Lock();
    if (index >= count) {
        lock.Unlock();
        return false;
    }
    int* entry = entries + index * 2;
    out[0] = entry[0];
    out[1] = entry[1];
    lock.Unlock();
    return true;
}
