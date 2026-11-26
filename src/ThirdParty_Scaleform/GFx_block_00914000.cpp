#include <intrin.h>

namespace GMemory { void* __stdcall Alloc(unsigned); }
struct Image { virtual void unused(); virtual void* Load(const char*); };
struct Resource { int unk0, unk4; void** unk8; };
struct Wrapper { char pad[28]; Wrapper* FUN_00913D70(Resource*, int); };
struct Log { char pad[20]; };
void FUN_00913CB0(void*, const char*, ...);
Resource* FUN_00913AE0();
// Loads an image and wraps the resulting resource.

struct RefObject { int unk0, unk4; struct Callbacks* unk8; };
struct Callbacks { void (__thiscall *add)(RefObject*); void (__fastcall *release)(RefObject*, int); };
struct Value { unsigned unk0, unk4; RefObject* unk8; Value* FUN_009869A0(const Value*); };
struct Table { unsigned count, mask; Value entries[1]; };

struct Buffer { Table* table; void FUN_00915360(); void FUN_00914F10(RefObject** value, unsigned hash); };
// Inserts a reference into a hash table, relocating an existing entry when needed.

struct HashObject { int pad[4]; int value; };
struct HashNode { int next; int key; HashObject* object; };
struct HashTable {
    HashNode* entries;
    int Find(const int* value, int index);
};

// Walks a hash chain and returns the matching entry index.

class GThread
{
public:
    char pad0[0xc];
    unsigned int unk18;

    bool GetExitFlag() const;
};

class ScaleformState {
public:
    unsigned char pad[0x15];
    unsigned char unk15;
    int FUN_00915F70(int);
    int FUN_00916080(int);
    void FUN_009165C0(float* out);
};

namespace GUI {
class ScaleformResourceFile {
public:
    virtual ~ScaleformResourceFile();
    virtual void GetFilePath();
    virtual bool IsValid() const;
    virtual void vf0C();
    virtual int Tell();
    virtual __int64 LTell();
};
}

class GFILEFile {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34();
    virtual int vf38(int, int);
    // Forwards the first and third arguments to the preceding virtual method.
    __int64 FUN_00916BC0(int a, int b, int c);
};

struct FileState;
struct RefOps {
    void (__thiscall *addRef)(FileState*);
    void (__fastcall *release)(FileState*, int);
};
struct FileState {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual int vf10();
    int unk04;
    RefOps* unk08;
};
extern "C" int __cdecl inflateInit_(void*, const char*, int);
struct StreamState {
    FileState* file;
    int stream[14];
    int unk3c, unk40;
    char unk44;
    int unk48, unk4c, unk50, unk54;
    StreamState* FUN_00916BE0(FileState*);
};
// Initializes the decompression stream for the supplied file.

// From src/ThirdParty_Scaleform/0x00914E70_FUN_00914E70.cpp
// FUNCTION: 0x00914E70
Wrapper* FUN_00914E70(const char* name, Image* loader, Log* log) {
    Resource* resource = loader ? (Resource*)loader->Load(name) : 0;
    if (!resource) {
        if (log) FUN_00913CB0((char*)log + 20, "Could not load user image \"%s\" - GFxImageLoader failed or not specified\n", name);
        resource = FUN_00913AE0();
    }
    Wrapper* result;
    if (resource) {
        Wrapper* p = (Wrapper*)GMemory::Alloc(28);
        if (p) result = p->FUN_00913D70(resource, 1);
        else result = 0;
    } else result = 0;
    if (resource) ((void (__fastcall *)(Resource*, int))resource->unk8[1])(resource, 0);
    return result;
}

// From src/ThirdParty_Scaleform/0x00914EF0_FUN_00914EF0.cpp
// FUNCTION: 0x00914EF0
void __fastcall FUN_00914EF0(int* object) {
    int* handler = (int*)object[2];
    if (handler) {
        typedef void (__fastcall *Callback)(int*, int);
        Callback* callbacks = (Callback*)handler[2];
        callbacks[1](handler, 0);
    }
    object[0] = -2;
}

// From src/ThirdParty_Scaleform/0x00914F10_FUN_00914F10.cpp
// FUNCTION: 0x00914F10
void Buffer::FUN_00914F10(RefObject** value, unsigned hash) {
    FUN_00915360();
    hash &= table->mask;

    ++table->count;
    Table* t = table;
    Value* entry = &t->entries[hash];
    if (entry->unk0 == 0xfffffffe) {
        entry->unk0 = 0xffffffff;
        if (*value) (*value)->unk8->add(*value);
        entry->unk8 = *value; _ReadWriteBarrier();
        entry->unk4 = hash;
        return;
    }
    unsigned freeIndex = hash;
    do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].unk0 != 0xfffffffe);
    Value* freeEntry = &t->entries[freeIndex];
    unsigned prev = entry->unk4;
    if (prev == hash) {
        if (freeEntry) freeEntry->FUN_009869A0(entry);
        if (*value) (*value)->unk8->add(*value);
        if (entry->unk8) entry->unk8->unk8->release(entry->unk8, 0);
        entry->unk8 = *value; _ReadWriteBarrier();
        entry->unk0 = freeIndex;
        entry->unk4 = hash;
    } else {
        Value* p = &t->entries[prev];
        while (p->unk0 != hash) { p = &t->entries[p->unk0]; }
        if (freeEntry) freeEntry->FUN_009869A0(entry);
        p->unk0 = freeIndex;
        if (*value) (*value)->unk8->add(*value);
        if (entry->unk8) entry->unk8->unk8->release(entry->unk8, 0);
        entry->unk8 = *value; _ReadWriteBarrier();
        entry->unk4 = hash;
        entry->unk0 = 0xffffffff;
    }
}

// From src/ThirdParty_Scaleform/0x009154A0_FUN_009154A0.cpp
// FUNCTION: 0x009154A0
int HashTable::Find(const int* value, int index) {
    int result = index;
    HashNode* node = (HashNode*)((char*)entries + 8) + index;
    if (node->next != -2 && node->key == index) {
        while (node->key != index || node->object->value != *value) {
            result = node->next;
            if (result == -1) return -1;
            node = (HashNode*)((char*)entries + 8) + result;
        }
        return result;
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x00915B00_FUN_00915B00.cpp
// FUNCTION: 0x00915B00
bool GThread::GetExitFlag() const
{
    return ((this->unk18 >> 4) & 1) != 0;
}

// From src/ThirdParty_Scaleform/0x00915B10_FUN_00915B10.cpp
// FUNCTION: 0x00915B10
unsigned int __fastcall FUN_00915B10(const unsigned int* value)
{
    return (value[3] >> 1) & 1;
}

// From src/ThirdParty_Scaleform/0x00915B20_FUN_00915B20.cpp
// FUNCTION: 0x00915B20
float FUN_00915B20(float param_1)
{
    return param_1 / 20.0;
}

// From src/ThirdParty_Scaleform/0x009165C0_FUN_009165C0.cpp
// FUNCTION: 0x009165C0
void ScaleformState::FUN_009165C0(float* out) {
    unk15 = 0;
    int seed = FUN_00915F70(5);
    int value = FUN_00916080(seed);
    out[0] = (float)value;
    value = FUN_00916080(seed);
    out[2] = (float)value;
    value = FUN_00916080(seed);
    out[1] = (float)value;
    value = FUN_00916080(seed);
    out[3] = (float)value;
}

// From src/ThirdParty_Scaleform/0x00916B00_FUN_00916B00.cpp
// FUNCTION: 0x00916B00
__int64 GUI::ScaleformResourceFile::LTell() {
    return Tell();
}

// From src/ThirdParty_Scaleform/0x00916BC0_FUN_00916BC0.cpp
// FUNCTION: 0x00916BC0
__int64 GFILEFile::FUN_00916BC0(int a, int b, int c) {
    return vf38(a, c);
}

// From src/ThirdParty_Scaleform/0x00916BE0_FUN_00916BE0.cpp
// FUNCTION: 0x00916BE0
StreamState* StreamState::FUN_00916BE0(FileState* f) {
    file = 0;
    if (f) {
        f->unk08->addRef(f);
        if (file) file->unk08->release(file, 0);
    }
    file = f;
    unk3c = f->vf10();
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    stream[8] = 0;
    stream[9] = 0;
    stream[10] = 0;
    stream[0] = 0;
    stream[1] = 0;
    stream[3] = 0;
    stream[4] = 0;
    if (inflateInit_(stream, "1.2.3", 0x38)) {
        unk48 = 1;
        return this;
    }
    unk54 = 0;
    unk50 = 0;
    unk4c = 0;
    return this;
}
