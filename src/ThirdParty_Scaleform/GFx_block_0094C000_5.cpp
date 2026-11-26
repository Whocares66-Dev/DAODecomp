#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

// Embedded shape data, distinct from the resource base.
struct GFxShapeNoStyles
{
    int pad0[4];
    void FUN_0094A830(float value, int arg, float scale);
};

class GFxShapeCharacterDef
{
public:
    char pad0[0x10];
    GFxShapeNoStyles shape;
    void vfunction11(float value, int arg);
};

class GFxConstShapeWithStyles {
public:
    int pad0[15];
    int field_0x3C;
    int pad1;
    int field_0x44;
    int vfunction12(int* param_1);
};

class GFxShapeWithStyles {
public:
    char pad0[0x68];
    unsigned field_68;
    unsigned field_6C;
    int vfunction12(unsigned* out);
};

// Writes the style count and returns the value at +0x68 when the count is nonzero.

struct GASStringNode {
    int pad0[3];
    unsigned refCount;

    void FUN_009802B0() throw();
};

struct FUN_009804B0Receiver {
    GASStringNode* FUN_009804B0(const char* text);
};

struct GASString {
    GASStringNode* node;

    __forceinline GASString(FUN_009804B0Receiver& strings, const char* text)
        : node(strings.FUN_009804B0(text))
    {
        ++node->refCount;
    }

    __forceinline ~GASString() throw()
    {
        GASStringNode* retained = node;
        --retained->refCount;
        if (!retained->refCount)
            retained->FUN_009802B0();
    }
};

struct GASEnvironment;

struct GFxASCharacter {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual GASEnvironment* vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4(int arg1, int arg2);
};

struct GASValue {
    unsigned char type;
    int unk4[3];

    GFxASCharacter* FUN_00982CA0(GASEnvironment* env);
    void FUN_00983360();
};

// The verified environment exposes the context as the raw unk78 field.
// This receiver supplies the lookup operation absent from that header.
struct FUN_0093D7E0Receiver {
    bool FUN_0093D7E0(const GASString&, GASValue*, int, int, int, int) throw();
};

struct GFxMovieRoot {
    char pad0[0x24];
    GFxASCharacter* unk24;

    bool FUN_0094D680(const char* name, int arg1, int arg2);
};

// Resolves a named character and forwards both arguments to its virtual method.

struct Entry94DB90 { int a; float b, c; short d; char unkE, unkF, unk10; char pad[3]; };
struct Owner94DB90 {
    Entry94DB90 entries[100];
    int unk7D0, unk7D4;
    float unk7D8[8];
    unsigned unk7F8;
};
Entry94DB90* __fastcall FUN_0094DB90(Owner94DB90* self) {
    if (self->unk7D4 == 100) { ++self->unk7D0; self->unk7D4 = 99; if (self->unk7D0 == 100) self->unk7D0 = 0; }
    unsigned index = self->unk7D0 + self->unk7D4;
    if (index >= 100) index -= 100;
    ++self->unk7D4;
    return &self->entries[index];
}
// Drains pending updates into the circular queue and returns the next entry.

struct GMatrix2D {
 void SetIdentity();
 void FUN_0097B090(GMatrix2D*);
 GMatrix2D* FUN_0094DDD0(GMatrix2D*);
};
// Sets the supplied matrix to identity, then applies it to this matrix.

class SharedStateOwner : public GRefCountBaseImpl { public:
    void FUN_0094DE00();
};
class GFxSharedState {
public:
    virtual ~GFxSharedState() {}
};
typedef void (__fastcall *ReleaseFn)(void*, int);
__forceinline void release(void* p) {
    if (p) (*(ReleaseFn**)((char*)p + 8))[1](p, 0);
}
// Releases four state references and destroys the shared state and reference-counted base.

struct Flag { unsigned char value; Flag(unsigned char x) : value(x) {} Flag(const Flag& x) : value(x.value) {} };
void __stdcall FUN_0094DCF0(int, int, int, int, Flag);

struct Result;
struct Allocator {
    virtual void f0(); virtual void f1(); virtual void f2();
    virtual Result* f3(int);
};
struct Context { char pad0[0x10]; Allocator allocator; };
struct Arg { void* value; unsigned char type; };
struct Result {
    virtual void f0(); virtual void f1(); virtual void f2();
    virtual void f3(void*, Arg*);
    char pad4[4];
    void** unk8;
};
struct Object {
    char pad0[0xc0]; Context* unkC0; char padC4[0x910]; void* unk9D4;
    void FUN_0094E020();
};
// Allocates an object, initializes it with the stored value, and releases it.

struct LookupData {
    char pad0[0x18];
    int* entries;
    unsigned count;
    int FUN_0094E080(int key);
};

// Scans 8-byte key/value entries and returns the value for a matching key.

struct StateBlock
{
    volatile unsigned v[26];
    StateBlock();
};

// Clears the 26-word state block and initializes three flags.

namespace Multithreading {
template<class T> struct SynchSafePointer { int data[3]; bool operator==(const SynchSafePointer& other) const; };
}
struct Node {
 Node* next; int unk04; int unk08; int unk0C; unsigned unk10; int unk14; short unk18; char pad1A[6]; Multithreading::SynchSafePointer<int> unk20; int unk2C;
};
struct Bucket { Node* first; int unk04; int unk08; };
// Searches a bucket for a node matching the supplied fields.

// From src/ThirdParty_Scaleform/0x0094C4C0_FUN_0094C4C0.cpp
// FUNCTION: 0x0094C4C0
void GFxShapeCharacterDef::vfunction11(float value, int arg)
{
    shape.FUN_0094A830(value, arg, 100.0f);
}

// From src/ThirdParty_Scaleform/0x0094CB00_FUN_0094CB00.cpp
// FUNCTION: 0x0094CB00 GFxConstShapeWithStyles::vfunction12
int GFxConstShapeWithStyles::vfunction12(int* param_1)
{
    *param_1 = field_0x44;
    return field_0x3C;
}

// From src/ThirdParty_Scaleform/0x0094CDD0_FUN_0094CDD0.cpp
// FUNCTION: 0x0094CDD0
int GFxShapeWithStyles::vfunction12(unsigned* out)
{
    *out = field_6C;
    if (field_6C > 0)
        return field_68;
    return 0;
}

// From src/ThirdParty_Scaleform/0x0094D680_FUN_0094D680.cpp
// FUNCTION: 0x0094D680
bool GFxMovieRoot::FUN_0094D680(const char* name, int arg1, int arg2)
{
    if (!unk24)
        return false;

    GASEnvironment* env = unk24->vf5C();
    const char* text = name;
    GASValue value;
    value.type = 0;
    GASGlobalContext* global = reinterpret_cast<GASGlobalContext*>(env->unk78);
    bool found = reinterpret_cast<FUN_0093D7E0Receiver*>(env)->FUN_0093D7E0(GASString(*reinterpret_cast<FUN_009804B0Receiver*>(reinterpret_cast<char*>(global) + 0x23c), text), &value, 0, 0, 0, 0);
    if (found) {
        GFxASCharacter* character = value.FUN_00982CA0(env);
        if (character) {
            character->vfE4(arg1, arg2);
            if (value.type >= 5)
                value.FUN_00983360();
            return true;
        }
    }

    if (value.type >= 5)
        value.FUN_00983360();
    return false;
}

// From src/ThirdParty_Scaleform/0x0094DD30_FUN_0094DD30.cpp
// FUNCTION: 0x0094DD30
Entry94DB90* __fastcall FUN_0094DD30(Owner94DB90* self) {
    if (!self->unk7D4) {
        unsigned i = 0;
        unsigned mask = 1;
        float* pos = &self->unk7D8[1];
        for (; i < 4; ++i, mask *= 2) {
            if (self->unk7F8 & mask) {
                Entry94DB90* e = FUN_0094DB90(self);
                e->a = 0;
                e->unk10 = (char)i;
                e->b = pos[-1];
                e->c = pos[0];
                e->d = 0;
                e->unkF = 0x40;
                self->unk7F8 &= ~mask;
                pos += 2;
            } else {
                pos += 2;
            }
        }
        if (!self->unk7D4) return 0;
    }
    int index = self->unk7D0++;
    --self->unk7D4;
    if (self->unk7D0 == 100) self->unk7D0 = 0;
    return &self->entries[index];
}

// From src/ThirdParty_Scaleform/0x0094DDD0_FUN_0094DDD0.cpp
// FUNCTION: 0x0094DDD0
GMatrix2D* GMatrix2D::FUN_0094DDD0(GMatrix2D* m) { m->SetIdentity(); FUN_0097B090(m); return m; }

// From src/ThirdParty_Scaleform/0x0094DE00_FUN_0094DE00.cpp
// FUNCTION: 0x0094DE00
void SharedStateOwner::FUN_0094DE00()
{
    void** states = (void**)((char*)this + 0x14);
    release(states[3]);
    release(states[2]);
    release(states[1]);
    release(states[0]);
    GFxSharedState* shared = this ? (GFxSharedState*)((char*)this + 0x10) : 0;
    shared->GFxSharedState::~GFxSharedState();
    this->GRefCountBaseImpl::~GRefCountBaseImpl();
}

// From src/ThirdParty_Scaleform/0x0094DEB0_FUN_0094DEB0.cpp
// FUNCTION: 0x0094DEB0
void __stdcall FUN_0094DEB0(int value)
{
    FUN_0094DCF0(0, 0, value, 1, Flag(0x80));
}

// From src/ThirdParty_Scaleform/0x0094E020_FUN_0094E020.cpp
// FUNCTION: 0x0094E020
void Object::FUN_0094E020() {
    Arg arg;
    arg.value = unk9D4;
    Allocator* a = &unkC0->allocator;
    arg.type = 8;
    Result* result = a->f3(0x1b);
    if (result) {
        result->f3(unk9D4, &arg);
        ((void (__fastcall *)(Result*, int))result->unk8[1])(result, 0);
    }
}

// From src/ThirdParty_Scaleform/0x0094E080_FUN_0094E080.cpp
// FUNCTION: 0x0094E080
int LookupData::FUN_0094E080(int key) {
    for (unsigned i = 0; i < count; ++i) {
        if (entries[i * 2] == key)
            return entries[i * 2 + 1];
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0094E510_FUN_0094E510.cpp
// FUNCTION: 0x0094E510
StateBlock::StateBlock()
{
    v[1] = 0;
    v[2] = 0;
    v[0] = 0;
    v[4] = 0;
    v[5] = 0;
    v[3] = 0;
    v[7] = 0;
    v[8] = 0;
    v[6] = 0;
    v[10] = 0;
    v[11] = 0;
    v[9] = 0;
    v[13] = 0;
    v[14] = 0;
    v[12] = 0;
    v[16] = 0;
    v[17] = 0;
    v[15] = 0;
    v[19] = 0;
    v[20] = 0;
    v[18] = 0;
    v[21] = 1;
    v[22] = 0;
    v[25] = 1;
    v[23] = 1;
    v[24] = 0;
}

// From src/ThirdParty_Scaleform/0x0094E570_FUN_0094E570.cpp
// FUNCTION: 0x0094E570
Node* __fastcall FUN_0094E570(Bucket* buckets, void*, int index, const Node* key) {
 Node* p = buckets[index].first;
 while (p) {
  if (p->unk04 == key->unk04 && p->unk0C == key->unk0C && p->unk08 == key->unk08 && p->unk2C == key->unk2C && p->unk20 == key->unk20 && p->unk10 == key->unk10 && (!(p->unk10 & 0x20000) || p->unk18 == key->unk18)) return p;
  p = p->next;
 }
 return 0;
}
