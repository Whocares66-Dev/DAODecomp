#include <string.h>

namespace OC3Ent {
struct Face {
    static void FxFree(void* p, int bytes);
};
}

// Frees the block at [this] (count at +4 scaled by 4 bytes) and zeroes the three fields.
struct FaceFxArray {
    void* data;      // +0
    int count;       // +4
    void* unk8;      // +8
    void Clear();
};

struct FxStream {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void Read(void*, int); virtual void Write(void*, int);
};
struct FxArchive { FxStream* stream; int mode; int endian; char active; };
__forceinline bool Saving(FxArchive* a) { if(a->mode==4 || a->mode==2 || a->mode==3) return true; return false; }
// Serializes a four-byte value, reversing its byte order when needed.

struct ContainerAt28 { int* items; int unk4; unsigned count; };
struct FaceFXObject {
    char pad0[0x28];
    ContainerAt28* entries;
    unsigned Find(int value);
};

struct FxObject {
    int pad[11];
    void (__cdecl *unk2C)(float);
    float unk30;
    int unk34;
    float unk38, unk3C, unk40;
    FxObject* FUN_00A0E270(int);
};
void __cdecl FUN_00A0DEF0(FxObject*, int);
// Advances the progress counter and invokes its callback when the threshold is exceeded.

struct FxTicker;
void FUN_00A0E020(FxTicker* self, int arg);

struct FxTicker {
    char pad0[0x2c];
    void (*callback)(float);
    float threshold;
    int counter;
    float divisor;
    float current;
    float last;
    FxTicker* FUN_00A0E350(int arg);
};

// Calls the base update, then advances a counter by 4 and fires the callback when enough time has passed.

// Opaque constructed type; its source class name is not yet known.
struct FUN_00A0E4D0 { FUN_00A0E4D0(); };

inline void* operator new(unsigned int, void* p) { return p; }
void operator delete(void*, void*);

// Constructs an unnamed FaceFX object in caller-provided storage with placement cleanup on failure.

class FirstMember12 {
public:
    int a, b, c;
    FirstMember12(const FirstMember12& other);
    ~FirstMember12();
};

class FaceFXRefPtr {
public:
    int a, b, c;
    FaceFXRefPtr(const FaceFXRefPtr& other);
};

class UnknownPair {
public:
    UnknownPair(const UnknownPair& other);
    FirstMember12 first;
    FaceFXRefPtr second;
    ~UnknownPair();
};

struct EntryList {
    void* entries;
    int pad;
    unsigned count;
    int FUN_00A0E9D0(int key);
};

bool FUN_00A08D30(void* entry, int key);

// Returns the index of the first matching entry, or -1.

struct Entry { unsigned int value[3]; unsigned short id; unsigned short pad; };
struct Bucket { Entry* entries; unsigned int unk4; unsigned int count; };
bool __cdecl FUN_00A08DE0(unsigned int*, const char*);
// Looks up a string in a hash bucket and returns its identifier.

struct FxArrElem {
    int unk0, unk4, unk8;
    ~FxArrElem();
};
struct FxArrOwner {
    char pad0[0x10];
    FxArrElem elems[0x80];
    void FUN_00A0F5C0();
    ~FxArrOwner();
};
// Destroys the owner's elements after its cleanup call.

struct First { int a,b,c,pad; First() : a(0),b(0),c(0) {} ~First(); };
struct Elem12 { int a,b,c; Elem12(); ~Elem12(); };
struct FUN_00A1BE10_Type {
 First first; int d,e,f,g; Elem12 items[0x80];
 FUN_00A1BE10_Type();
};
// Initializes the fields and constructs an array of 128 elements.

// From src/ThirdParty_FaceFX/0x00A0CBF0_FUN_00A0CBF0.cpp
// FUNCTION: 0x00A0CBF0
void FaceFxArray::Clear()
{
    OC3Ent::Face::FxFree(data, count * 4);
    data = 0;
    unk8 = 0;
    count = 0;
}

// From src/ThirdParty_FaceFX/0x00A0E020_FUN_00A0E020.cpp
// FUNCTION: 0x00A0E020
FxArchive& FUN_00A0E020(FxArchive& input, unsigned* value) {
 FxArchive* archive = &input;
 FxArchive* result = archive;
 if (archive->active != 0) {
  if (Saving(archive)) {
   if (archive->endian == 1) {
    unsigned temp = *value;
    unsigned i = 0, j = 3;
    do {
     ((unsigned char*)&temp)[i] ^= ((unsigned char*)&temp)[j];
     ((unsigned char*)&temp)[j] ^= ((unsigned char*)&temp)[i];
     ((unsigned char*)&temp)[i] ^= ((unsigned char*)&temp)[j];
     ++i; --j;
    } while (i < j);
    result->stream->Write(&temp, 4);
   } else result->stream->Write(value, 4);
   return *result;
  } else {
   result->stream->Read(value, 4);
   if (result->endian == 1) {
    unsigned i = 0, j = 3;
    do {
     ((unsigned char*)value)[i] ^= ((unsigned char*)value)[j];
     ((unsigned char*)value)[j] ^= ((unsigned char*)value)[i];
     ((unsigned char*)value)[i] ^= ((unsigned char*)value)[j];
     ++i; --j;
    } while (i < j);
   }
  }
 }
 return *result;
}

// From src/ThirdParty_FaceFX/0x00A0E220_FUN_00A0E220.cpp
// FUNCTION: 0x00A0E220
unsigned FaceFXObject::Find(int value) {
    unsigned count = entries->count;
    unsigned i = 0;
    if (count > 0) {
        int* p = entries->items;
        do {
            if (value == *p) return i;
            ++i;
            ++p;
        } while (i < count);
    }
    return 0xffffffff;
}

// From src/ThirdParty_FaceFX/0x00A0E270_FUN_00A0E270.cpp
// FUNCTION: 0x00A0E270
FxObject* FxObject::FUN_00A0E270(int arg) {
    FUN_00A0DEF0(this, arg);
    if (unk2C) {
        ++unk34;
        float value = (float)unk34 / unk38;
        unk3C = value;
        if (value - unk40 >= unk30) {
            unk2C(value);
            unk40 = unk3C;
        }
    }
    return this;
}

// From src/ThirdParty_FaceFX/0x00A0E350_FUN_00A0E350.cpp
// FUNCTION: 0x00A0E350
FxTicker* FxTicker::FUN_00A0E350(int arg)
{
    FUN_00A0E020(this, arg);
    if (callback) {
        counter += 4;
        float t = (float)counter / divisor;
        current = t;
        if (t - last >= threshold) {
            callback(t);
            last = current;
        }
    }
    return this;
}

// From src/ThirdParty_FaceFX/0x00A0E6C0_FUN_00A0E6C0.cpp
// FUNCTION: 0x00A0E6C0
void FUN_00A0E6C0_Construct(void* p) {
    new (p) FUN_00A0E4D0;
}

// From src/ThirdParty_FaceFX/0x00A0E710_FUN_00A0E710.cpp
// FUNCTION: 0x00A0E710
UnknownPair::UnknownPair(const UnknownPair& source)
    : first(source.first), second(source.second)
{
}

// From src/ThirdParty_FaceFX/0x00A0E9D0_FUN_00A0E9D0.cpp
// FUNCTION: 0x00A0E9D0
int EntryList::FUN_00A0E9D0(int key) {
    unsigned count = this->count;
    unsigned index = 0;
    if (count > 0) {
        int offset = 0;
        do {
            void* entry = (char*)this->entries + offset;
            if (FUN_00A08D30(entry, key))
                return index;
            ++index;
            offset += 0x10;
        } while (index < count);
    }
    return -1;
}

// From src/ThirdParty_FaceFX/0x00A0EA20_FUN_00A0EA20.cpp
// FUNCTION: 0x00A0EA20
bool __fastcall FUN_00A0EA20(void* self, void*, const char* text, unsigned short* out) {
    unsigned int hash = 0x1505;
    unsigned int len = strlen(text);
    for (unsigned int i = 0; i < len; ++i) hash = hash * 33 + text[i];
    Bucket* bucket = (Bucket*)((char*)self + 0x10) + (hash & 0x7f);
    Entry* p = bucket->entries;
    Entry* end = p + bucket->count;
    while (p != end) {
        if (FUN_00A08DE0(p->value, text)) {
            ++*(unsigned int*)((char*)self + 0xc);
            *out = p->id;
            return true;
        }
        ++p;
    }
    return false;
}

// From src/ThirdParty_FaceFX/0x00A0F6B0_FUN_00A0F6B0.cpp
// FUNCTION: 0x00A0F6B0
FxArrOwner::~FxArrOwner() {
    FUN_00A0F5C0();
}

// From src/ThirdParty_FaceFX/0x00A0F720_FUN_00A0F720.cpp
// FUNCTION: 0x00A0F720
FUN_00A1BE10_Type::FUN_00A1BE10_Type() : d(0),e(0),f(0),g(0) {}
