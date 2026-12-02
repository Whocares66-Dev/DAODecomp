#include <new>

namespace OC3Ent
{
namespace Face
{
struct FxName
{
    int *value;
    FxName(const FxName &other); // 0x00A08BC0
    ~FxName();                   // 0x00A09A90
    FxName &operator=(const FxName &);
    static const FxName NullName;
    __forceinline bool Equals(const FxName &other)
    {
        if (value)
            return *value == *other.value;
        value = NullName.value;
        return *value == *other.value;
    }
};
struct Node
{
    char pad[4];
    FxName name;
    char pad8[0x3c];
    float a, b;
    char pad4c[0xc];
};
struct Nodes
{
    char pad[4];
    Node *data;
    int unk8;
    unsigned count;
};
struct FxFaceGraph
{
    void *data;
    void Update(float, void *, void *);
};
struct Actor
{
    char pad[0xc];
    Nodes nodes;
    char pad1c[0x20];
};
struct Curve
{
    char pad[0x20];
    float FUN_00A16890(float);
};
struct Pair
{
    FxName name;
    float value;
};
struct Anim
{
    char pad[0xc];
    Curve *curves;
    int unk10;
    unsigned count;
    char pad18[0x10];
    Pair *pairs;
    int unk2c;
    unsigned pairCount;
};
struct FaceFXObject
{
    int FUN_00A1AB50(FxName *);
};
class FxActorInstance
{
  public:
    char pad0[8];
    Actor *actor;
    char padc[4];
    FxName name10, name14;
    Anim *anim;
    char pad1c[4];
    double unk20;
    float unk28, unk2c;
    unsigned char unk30, unk31;
    char pad32[2];
    int unk34;
    int buf38[3];
    bool unk44;
    bool PlayAnim(const FxName &, const FxName &, bool);
    void FUN_00A0B9E0(int, float, float, int, float, float);
    void PlayAnimAt(const FxName &, const FxName &, float);
};
} // namespace Face
} // namespace OC3Ent
using namespace OC3Ent::Face;

namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void *, unsigned int);
} // namespace Face
} // namespace OC3Ent

struct FaceFXRefEntry
{
    FxName ref;
    float value;
};

// The array's storage base. Its destructor destroys the entries and frees the
// buffer; the unwind funclet of 0x00A0CD40 jumps straight to it at 0x00A0CCF0,
// where it folds with FxArray<FxAnim::NamedValue>::Clear (FxArray.cpp).
struct FaceFXArrayBase
{
    FaceFXRefEntry *data;
    unsigned int capacity;
    unsigned int size;
    __forceinline FaceFXArrayBase(unsigned int n) : capacity(AllocEntries(n)), size(0)
    {
    }
    ~FaceFXArrayBase();
    unsigned int AllocEntries(unsigned int n)
    {
        FaceFXRefEntry *p;
        if (n == 0)
            p = 0;
        else
            p = (FaceFXRefEntry *)OC3Ent::Face::FxAlloc(n * 8);
        data = p;
        return n;
    }
};
struct FaceFXRefArray : FaceFXArrayBase
{
    FaceFXRefArray(const FaceFXRefArray &other);
};

// From
// src/ThirdParty_FaceFX/0x00A0C370_OC3Ent_Face_FxActorInstance_PlayAnimAt.cpp
// FUNCTION: 0x00A0C370
void FxActorInstance::PlayAnimAt(const FxName &group, const FxName &animation, float time)
{
    PlayAnim(group, animation, false);
    FUN_00A0B9E0(6, 0, 0, -1, 0, 0);
    if (anim)
    {
        Nodes *nodes = &actor->nodes;
        unsigned i;
        unsigned count = nodes->count;
        for (i = 0; i < count; i++)
            nodes->data[i].b = nodes->data[i].a;
        unsigned pairs = anim->pairCount;
        for (i = 0; i < pairs; i++)
        {
            Pair &pair = anim->pairs[i];
            float value = pair.value;
            unsigned n = nodes->count;
            unsigned j;
            for (j = 0; j < n; j++)
            {
                FxName &name = nodes->data[j].name;
                bool equal = name.Equals(pair.name);
                if (equal)
                {
                    if (j != 0xffffffff)
                        nodes->data[j].b = value;
                    break;
                }
            }
        }
        FxFaceGraph *graph = (FxFaceGraph *)((char *)actor + 0x3c);
        unsigned curves = anim->count;
        for (i = 0; i < curves; i++)
        {
            Curve *curve = &anim->curves[i];
            int index = ((FaceFXObject *)graph)->FUN_00A1AB50((FxName *)((char *)curve + 4));
            if (index != -1)
            {
                float *dest = (float *)((char *)graph->data + index * 0x48);
                dest[6] = curve->FUN_00A16890(time);
            }
        }
        graph->Update(time, buf38, &unk44);
    }
    name10 = FxName::NullName;
    name14 = FxName::NullName;
    unk20 = -2147483648.0;
    unk28 = -2147483648.0f;
    anim = 0;
    unk30 = 0;
    unk2c = -2147483648.0f;
    unk31 = 0;
    unk34 = 2;
}

// Same bytes as 0x00A0CCF0 (annotated in FxArray.cpp, where it folds).
FaceFXArrayBase::~FaceFXArrayBase()
{
    FaceFXRefEntry *end = data + size;
    for (FaceFXRefEntry *entry = data; entry != end; ++entry)
        if (entry)
            entry->ref.~FxName();
    OC3Ent::Face::FxFree(data, capacity * sizeof(*data));
    data = 0;
    size = 0;
    capacity = 0;
}

// From src/ThirdParty_FaceFX/0x00A0CD40_FUN_00A0CD40.cpp
// FUNCTION: 0x00A0CD40
FaceFXRefArray::FaceFXRefArray(const FaceFXRefArray &other) : FaceFXArrayBase(other.size)
{
    for (; size < other.size;)
    {
        const FaceFXRefEntry *s = other.data + size;
        FaceFXRefEntry *d = data + size;
        new (d) FaceFXRefEntry(*s);
        ++size;
    }
}
