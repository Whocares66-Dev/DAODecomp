#include "OC3Ent/Face/FxAnimCurve.h"

extern volatile int DAT_00C4BD50;
int FUN_00A0B8A0();
extern volatile int DAT_00C4BD58;
int FUN_00A0D1A0();
extern volatile int DAT_00C4BD54;
int FUN_00A0D880();

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned bytes);

struct FxAnim {
    char pad0[4];
    FxName name;
    char pad8[0x4c];
};

struct FxAnimGroup {
    char pad0[4];
    FxName name;
    FxAnim* anims;
    unsigned capacity;
    unsigned count;
};

struct FxAnimGroupNode {
    FxAnimGroup group;
    FxAnimGroupNode* next;
    FxAnimGroupNode* prev;
    static void __cdecl Construct(void* node);
};

struct FxActor {
    char pad0[0x6058];
    FxAnimGroup group;
    FxAnimGroup* groups;
    unsigned capacity;
    unsigned count;
    FxAnimGroupNode* head;
};

class FxActorInstance {
public:
    char pad0[8];
    FxActor* actor;
    char padC[4];
    FxName name10;
    FxName name14;
    FxAnim* anim;
    char pad1C[4];
    double unk20;
    float unk28;
    float unk2C;
    unsigned char unk30;
    unsigned char unk31;
    int unk34;

    bool PlayAnim(const FxName& animation, const FxName& group, bool flag);
};

} }

using namespace OC3Ent::Face;

static __forceinline bool EqualNames(FxName& name, const FxName& other) {
    if (name.entry)
        return *name.entry == *other.entry;
    name.entry = FxName::NullName.entry;
    return *name.entry == *other.entry;
}

static __forceinline FxAnimGroup* GetGroup(FxActor* actor, unsigned index) {
    unsigned count = actor->count;
    FxAnimGroup* group;
    if (index == 0) {
        group = &actor->group;
    } else if (index <= count) {
        group = &actor->groups[index - 1];
    } else {
        index -= count + 1;
        if (!actor->head) {
            actor->head = static_cast<FxAnimGroupNode*>(FxAlloc(sizeof(FxAnimGroupNode)));
            FxAnimGroupNode::Construct(actor->head);
            actor->head->next = actor->head;
            actor->head->prev = actor->head;
        }
        FxAnimGroupNode* node = actor->head->next;
        for (unsigned i = index; i; --i)
            node = node->next;
        group = &node->group;
    }
    return group;
}

static __forceinline FxAnim* FindAnim(FxActor* actor, const FxName& animation, const FxName& group) {
    const unsigned arrayCount = actor->count;
    unsigned count = arrayCount;
    if (!actor->head) {
        actor->head = static_cast<FxAnimGroupNode*>(FxAlloc(sizeof(FxAnimGroupNode)));
        FxAnimGroupNode::Construct(actor->head);
        actor->head->next = actor->head;
        actor->head->prev = actor->head;
    }
    FxAnimGroupNode* node = actor->head->next;
    if (!actor->head) {
        actor->head = static_cast<FxAnimGroupNode*>(FxAlloc(sizeof(FxAnimGroupNode)));
        FxAnimGroupNode::Construct(actor->head);
        actor->head->next = actor->head;
        actor->head->prev = actor->head;
    }
    FxAnimGroupNode* end = actor->head;
    unsigned index = 0;
    if (node != end) {
        do {
            FxName& candidate = node->group.name;
            bool same;
            if (candidate.entry) {
                same = *candidate.entry == *group.entry;
            } else {
                candidate.entry = FxName::NullName.entry;
                same = *candidate.entry == *group.entry;
            }
            if (same) {
                count = index + arrayCount + 1;
                goto found;
            }
            node = node->next;
            ++index;
        } while (node != end);
    }
    for (index = 0; index < count; ++index) {
        FxName& candidate = actor->groups[index].name;
        bool same;
        if (candidate.entry) {
            same = *candidate.entry == *group.entry;
        } else {
            candidate.entry = FxName::NullName.entry;
            same = *candidate.entry == *group.entry;
        }
        if (same) {
            count = index + 1;
            goto found;
        }
    }
    if (EqualNames(actor->group.name, group)) {
        count = 0;
        goto found;
    }
    return 0;

found:
    index = count;
    if (index == ~0u)
        return 0;
    FxAnimGroup* g = GetGroup(actor, index);
    count = g->count;
    for (index = 0; index < count; ++index) {
        if (EqualNames(g->anims[index].name, animation)) {
            if (index != ~0u)
                return &g->anims[index];
            break;
        }
    }
    return 0;
}

inline void* operator new(unsigned int, void* p) { return p; }
void operator delete(void*, void*);

// Constructs an FxAnimCurve in caller-provided storage with placement cleanup on failure.

struct FxArchive {
    void FUN_00A0C790(void* buffer, unsigned int count);
};

// Reverses the byte order of each four-byte archive value in place.

extern const double DAT_00B57368;
class FxFaceState { public: void GetRange(float*, float*); char pad[0x20]; };
// Aggregates the ranges of the contained face states.

namespace OC3Ent { namespace Face { void FxFree(void*, unsigned int); } }
typedef struct {
    virtual void f0();
    virtual void f1();
    virtual void f2(int);
    char pad[0x50];
} Element;
typedef struct { Element* data; unsigned int capacity; unsigned int size; } Array;
// Destroys each element and frees the backing allocation.

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, FxClass*, int, int, FxObject* (__cdecl*)());
};
} }
extern OC3Ent::Face::FxClass* DAT_00C4BDA4;
OC3Ent::Face::FxClass* fun_00A12DC0();
OC3Ent::Face::FxObject* __cdecl FUN_00A0CFA0();
// Creates class metadata for FxAnimGroup, derived from FxNamedObject.

struct Triple { int a,b,c; void FUN_00A0D6C0(const Triple*); void FUN_00A0C980(); Triple* FUN_00A0D770(const Triple*); };
__forceinline void swapword(int& a, int& b) { int x = a; a = b; b = x; }
// Exchanges three words through a temporary object.

struct Inner { void FUN_00A0D770(Inner* other); };
struct Outer {
    int pad0, pad4;
    Inner inner;
    Outer* FUN_00A12CF0(Outer* other);
    Outer* FUN_00A0D980(Outer* other);
};
// Copies the outer value and its inner member.

// From src/ThirdParty_FaceFX/0x00A0C7E0_FUN_00A0C7E0.cpp
// FUNCTION: 0x00A0C7E0
void __fastcall FUN_00A0C7E0(int* self)
{
    *(float*)&self[6] = 3.4028234663852886e+38f;
    *(float*)&self[7] = 1.1754943508222875e-38f;
    float low = 0.0f, high = 0.0f;
    unsigned count = self[5];

    for (unsigned i = 0; i < count; ++i) {
        ((FxFaceState*)((char*)self[3] + i * 0x20))->GetRange(&low, &high);
        float a = low < *(float*)&self[6] ? low : *(float*)&self[6];
        *(float*)&self[6] = a;
        float b = high > *(float*)&self[7] ? high : *(float*)&self[7];
        *(float*)&self[7] = b;
    }
    if (*(float*)&self[6] == 3.4028234663852886e+38 && *(float*)&self[7] == DAT_00B57368) {
        *(float*)&self[6] = 0.0f;
        *(float*)&self[7] = 1.0f;
    }
}
