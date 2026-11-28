#include "GASGlobalContext.h" // verified class header (tools/adopt.py)
#include "Stub.h"

struct RefObj
{
    const char *text;
    void *manager;
    RefObj *lowerCase;
    int refCount;
    unsigned flags;
    unsigned length;
    void FUN_009802B0() throw();
    __forceinline int *DropReference()
    {
        --refCount;
        return &refCount;
    }
};
struct ScaleformStringRef
{
    RefObj *node;
    __forceinline ScaleformStringRef() throw()
    {
    }
    bool FUN_0091F920(const char *) const;
    __forceinline ~ScaleformStringRef() throw()
    {
        RefObj *p = node;
        if (*p->DropReference() == 0)
            p->FUN_009802B0();
    }
};
struct RefPtr
{
    void *p;
    void Release() throw();
    __forceinline ~RefPtr() throw()
    {
        Release();
    }
};
struct GASValue
{
    unsigned char type;
    int pad[3];
    void FUN_0091F9A0(const ScaleformStringRef &) throw();
    void FUN_0091F9D0(double) throw();
    void FUN_0091F9F0(unsigned char) throw();
    void FUN_0092A5A0(unsigned) throw();
    void FUN_00983360() throw();
    void FUN_00984200(void *) throw();
    __forceinline void SetType(unsigned char t)
    {
        FUN_00983360();
        type = t;
    }
};
struct Owner
{
    int pad0[0x78 / 4];
    GASGlobalContext *unk78;
    ScaleformStringRef *FUN_0091FA10(ScaleformStringRef *, const char *) throw();
    __forceinline const ScaleformStringRef &MakeString(const char *text,
                                                       const ScaleformStringRef &temp = ScaleformStringRef()) throw()
    {
        return *FUN_0091FA10((ScaleformStringRef *)&temp, text);
    }
    ScaleformStringRef FUN_0091FA50(const RefPtr &) throw();
};
struct GFxDisplayTransform
{
    int x, y;
    double xscale, yscale, rotation;
    float m[6];
};
struct AlignedTransform
{
    GFxDisplayTransform transform;
};
GFxDisplayTransform *__fastcall FUN_0092A650(GFxDisplayTransform *) throw();
double FUN_00920130(double);
float FUN_00915B20(float);
unsigned FUN_0092AAD0(unsigned);
struct GFxEditTextCharacter;
struct GFxASCharacter
{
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
    virtual Owner *vf5C();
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
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual bool vfF4(int, GASValue *, bool);
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual unsigned vf12C();
    virtual unsigned vf130();
    int FUN_0097ED00(const ScaleformStringRef &);
    GFxDisplayTransform *FUN_0092C6C0(GFxDisplayTransform *, bool);
    bool FUN_00920A40();
    unsigned char FUN_0092ABE0();
    unsigned char FUN_00920730();
};
struct Wrapper
{
    RefPtr FUN_00990E20() throw();
    RefPtr FUN_00990E40() throw();
    int FUN_009884B0();
    unsigned FUN_009965E0();
    unsigned FUN_00996600();
    unsigned FUN_009918A0();
    unsigned FUN_00991880();
    unsigned FUN_009975E0();
    unsigned FUN_009966A0();
    float FUN_00996620();
    float FUN_00996660();
    float FUN_0092A760();
    float FUN_0092A780();
    float FUN_0092A7A0();
    float FUN_0092A7C0();
    float FUN_0092A7E0();
    float FUN_0092A800();
    float FUN_0092A8C0();
    float FUN_0092A910();
    float FUN_0092A930();
    double FUN_0092AB50();
};
struct GFxEditTextCharacter
{
    int pad0[8];
    unsigned short unk20;
    unsigned short pad22;
    int pad24[3];
    Wrapper *unk30;
    int unk34, unk38;
    union {
        unsigned unk3C;
        struct
        {
            unsigned char pad3C[3];
            unsigned char unk3F;
        };
    };
    union {
        unsigned unk40;
        struct
        {
            unsigned char pad40[3];
            unsigned char unk43;
        };
    };
    ScaleformStringRef unk44;
    int pad48[4];
    unsigned short unk58;
    unsigned short pad5A;
    RefPtr unk5C;
    void **unk60;
    int pad64[6];
    unsigned char *unk7C;
    unsigned char *unk80;
    __forceinline unsigned char IsHtml() const
    {
        return (unk58 >> 1) & 1;
    }
    bool FUN_0092C7B0(Owner *, const ScaleformStringRef &, GASValue *);
};
// Resolves edit-text properties, falling back to the script object and global
// scope.

struct ScaleValue
{
    unsigned char type;
    double FUN_00983A20(int x);
    void FUN_00983360();
    void FUN_0092FB00(int x, ScaleValue *other);
};

// Forwards a value operation to another Scaleform object and caches the ratio.

struct Filter
{
    unsigned char state;
    unsigned int mask;
    unsigned int FUN_00983C00(int *p);
    void FUN_00983360();
    // Combines two filters' results over the same argument.
    void FUN_0092FB50(int *p, Filter *other);
};

struct Obj
{
    unsigned char state;
    unsigned char pad[3];
    unsigned result;
    unsigned FUN_00983C00(Obj *other);
    void FUN_00983360();
    void FUN_0092FB90(Obj *value, Obj *other);
};
// Forwards a value into two objects and finalizes the receiver when its state
// is at least five.

// XORs two converted values and stores the result in the receiver.
struct HashRecord
{
    unsigned char unk0;
    unsigned unk4;
    unsigned char pad[3];
    unsigned FUN_00983C00(const int &value);
    void FUN_00983360();
    void FUN_0092FBD0(int *key, HashRecord *other);
};

class FUN_0092FC10_Class
{
  public:
    unsigned char type;
    unsigned char pad[3];
    int value;
    int FUN_00983C00(int *value);
    void FUN_00983360();
    void FUN_0092FC10(int *param_1, FUN_0092FC10_Class *param_2);
};

struct ScaleformThing
{
    int FUN_00983C00(int value);
    void FUN_00983360();
    void FUN_0092FC50(int value, ScaleformThing *other);
    unsigned char state;
    int result;
};

// Function computes a shifted result and updates the object's state.

// best attempt, score 0 (0 = match), flash, from a run that did not finish
// (no-result: rate limited: agy usage limit: AGY_ERROR:
// {"short_error":"RESOURCE_EXHAUSTED (code 429): Individual quota reached.
// Pleas)
struct ScaleformState
{
    unsigned char state;
    unsigned value;
    int FUN_00983CF0(unsigned *);
    void FUN_00983360();
    void FUN_0092FC90(unsigned *, void *);
};

struct ScaleformOperand
{
    int FUN_00983C00(unsigned *);
};

// Forwards state updates through Scaleform helpers and stores a shifted value.

struct FUN_009804B0
{
    int unk0[30];
    int unk78;
    int unk7C[139];
    int unk2A8;
    int *GetThing(char *key);
};

struct FUN_0092A6A0Owner
{
    int unk0[30];
    FUN_009804B0 *unk78;
    int *Attach(int *out, char *key);
};

struct Result
{
    int unk0[3];
    int unkC;
};
struct Receiver
{
    Result *FUN_009804B0(char *key);
};
struct Data
{
    char pad[0x22c];
    Receiver receiver;
};
struct ScaleformObject
{
    Data *data;
    Result **FUN_0092FD40(Result **out, char *key);
};
// Writes the lookup result to the output and increments its reference count.

// From src/ThirdParty_Scaleform/0x0092C7B0_FUN_0092C7B0.cpp
// FUNCTION: 0x0092C7B0
bool GFxEditTextCharacter::FUN_0092C7B0(Owner *context, const ScaleformStringRef &key, GASValue *out)
{
    GFxASCharacter *character = (GFxASCharacter *)((char *)this - 0x6c);
    __declspec(align(64)) int alignment;
    AlignedTransform value;
    int property = character->FUN_0097ED00(key);
    switch (property)
    {
    case 0: {
        FUN_0092A650(&value.transform);
        character->FUN_0092C6C0(&value.transform, false);
        out->FUN_0091F9D0(FUN_00920130((double)value.transform.x));
        return true;
    }
    case 1: {
        FUN_0092A650(&value.transform);
        character->FUN_0092C6C0(&value.transform, false);
        out->FUN_0091F9D0(FUN_00920130((double)value.transform.y));
        return true;
    }
    case 0x2b:
        out->FUN_0091F9F0((unk58 >> 1) & 1);
        return true;
    case 0x2c:
        if (character->FUN_00920A40())
            out->FUN_0091F9A0(context->FUN_0091FA50(unk5C));
        else
        {
            unsigned char html = IsHtml();
            Wrapper *doc = unk30;
            if (html)
                out->FUN_0091F9A0(context->FUN_0091FA50(doc->FUN_00990E40()));
            else
                out->FUN_0091F9A0(context->FUN_0091FA50(doc->FUN_00990E20()));
        }
        return true;
    case 0x26: {
        Wrapper *doc = unk30;
        out->FUN_0091F9A0(context->FUN_0091FA50(doc->FUN_00990E20()));
        return true;
    }
    case 0x29: {
        unsigned v = *(unsigned *)(*(char **)(*(char **)((char *)unk30 + 0x10) + 0x24) + 0x20);
        unsigned short high = 0;
        high = (unsigned short)(((unsigned char)(v >> 16) << 8) | (unsigned char)(v >> 8));
        out->FUN_0092A5A0((high << 8) | (unsigned char)v);
        return true;
    }
    case 0x27:
        out->FUN_0091F9D0((int)FUN_00915B20(unk30->FUN_00996620()));
        return true;
    case 0x28:
        out->FUN_0091F9D0((int)FUN_00915B20(unk30->FUN_00996660()));
        return true;
    case 0x2a:
        out->FUN_0091F9D0((unsigned)((Wrapper *)*(void **)((char *)unk30 + 0x10))->FUN_009884B0());
        return true;
    case 0x2e:
        if (!(unk58 & 1))
            out->FUN_0091F9A0(context->MakeString("none"));
        else
            switch (*(unsigned char *)((char *)unk30 + 0x14c) & 3)
            {
            case 0:
                out->FUN_0091F9A0(context->MakeString("left"));
                break;
            case 1:
                out->FUN_0091F9A0(context->MakeString("right"));
                break;
            case 2:
                out->FUN_0091F9A0(context->MakeString("center"));
                break;
            default:
                out->SetType(0);
                break;
            }
        return true;
    case 0x2f:
        out->FUN_0091F9F0((*(unsigned char *)((char *)unk30 + 0x14d) >> 3) & 1);
        return true;
    case 0x30:
        out->FUN_0091F9F0((*(unsigned char *)((char *)unk30 + 0x14d) >> 2) & 1);
        return true;
    case 0x31:
        out->FUN_0091F9F0(unk43 != 0);
        return true;
    case 0x32:
        if (unk44.node->length != 0)
            out->FUN_0091F9A0(unk44);
        else
            out->SetType(1);
        return true;
    case 0x33:
        out->FUN_0091F9F0(character->FUN_0092ABE0());
        return true;
    case 0x34:
        out->FUN_0091F9F0(~(*(unsigned char *)((char *)unk30 + 0x14d) >> 5) & 1);
        return true;
    case 0x42:
        out->FUN_0091F9F0((unk58 >> 2) & 1);
        return true;
    case 0x43:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9A0(unk7C ? *(ScaleformStringRef *)(unk7C + 4) : *(ScaleformStringRef *)&context->unk78->m10);
        return true;
    case 0x44:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0092A5A0(*(unsigned *)((char *)unk30 + 0x140) & 0xffffff);
        return true;
    case 0x36:
        out->FUN_0091F9D0(FUN_0092AAD0(unk30->FUN_009965E0()));
        return true;
    case 0x37:
        out->FUN_0091F9D0(unk30->FUN_00996600() + 1);
        return true;
    case 0x38:
        out->FUN_0091F9D0(unk30->FUN_009918A0() + 1);
        return true;
    case 0x39:
        out->FUN_0091F9D0(FUN_0092AAD0(unk30->FUN_00991880()));
        return true;
    case 0x3a:
        out->FUN_0091F9F0(unk3F != 0);
        return true;
    case 0x3b:
        out->FUN_0091F9D0(unk3C & 0xffffff);
        return true;
    case 0x3c:
        out->FUN_0091F9D0(unk40 & 0xffffff);
        return true;
    case 0x3d:
        out->FUN_0091F9D0(unk30->FUN_009975E0() + 1);
        return true;
    case 0x3e:
        out->FUN_0091F9A0(character->FUN_00920730() ? context->MakeString("dynamic") : context->MakeString("input"));
        return true;
    case 0x3f: {
        unsigned v = *(unsigned *)((char *)unk30 + 0x110);
        if (!v)
        {
            out->SetType(1);
            return true;
        }
        out->FUN_0091F9D0(v);
        return true;
    }
    case 0x40:
        out->FUN_0091F9F0((unk58 >> 4) & 1);
        return true;
    case 0x35:
        out->FUN_0091F9A0((*(unsigned char *)((char *)unk30 + 0x14d) & 0x40) ? context->MakeString("advanced")
                                                                             : context->MakeString("normal"));
        return true;
    case 0x41:
        out->FUN_0091F9F0((unk58 >> 7) & 1);
        return true;
    case 0x2d:
        out->SetType(0);
        if (unk60)
        {
            void *object = *unk60;
            if (object)
                out->FUN_00984200(object);
        }
        return true;
    case 0x45:
        if (character->vf5C()->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9F0((unk20 >> 11) & 1);
        return true;
    case 0x46:
        if (character->vf5C()->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9F0((unk58 >> 3) & 1);
        return true;
    case 0x47: {
        if (context->unk78->pad294[0] != 1)
            break;
        Stub *object = *(Stub **)((char *)unk30 + 0x11c);
        out->FUN_0091F9D0(object ? (double)object->GetDword_0x20() : -1.0);
        return true;
    }
    case 0x4f:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(character->FUN_0092ABE0() && *(void **)((char *)unk30 + 0x11c) ? (double)character->vf12C()
                                                                                         : -1.0);
        return true;
    case 0x50:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(character->FUN_0092ABE0() && *(void **)((char *)unk30 + 0x11c) ? (double)character->vf130()
                                                                                         : -1.0);
        return true;
    case 0x59:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9F0(*(unsigned char *)((char *)unk30 + 0x14d) >> 7);
        return true;
    case 0x5a:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(unk30->FUN_0092A760());
        return true;
    case 0x5b:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(unk30->FUN_0092A780());
        return true;
    case 0x5c:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(unk30->FUN_0092A7A0());
        return true;
    case 0x5e:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(unk30->FUN_0092A930());
        return true;
    case 0x5f:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(unk30->FUN_0092A8C0());
        return true;
    case 0x60:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(unk30->FUN_0092A7C0());
        return true;
    case 0x61:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(unk30->FUN_0092A7E0());
        return true;
    case 0x62:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(unk30->FUN_0092A910());
        return true;
    case 99:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9F0((*(unsigned char *)((char *)unk30 + 0x133) >> 6) & 1);
        return true;
    case 100:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9F0((*(unsigned char *)((char *)unk30 + 0x133) >> 5) & 1);
        return true;
    case 101:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0((unsigned)(((signed char)(*(unsigned char *)((char *)unk30 + 0x133) & 0x80) != 0) + 1));
        return true;
    case 102:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(unk30->FUN_0092A800());
        return true;
    case 0x48:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9D0(unk30->FUN_009966A0());
        return true;
    case 0x49:
        if (context->unk78->pad294[0] != 1)
            break;
        if (!(*(unsigned char *)((char *)unk30 + 0x14d) & 2))
        {
            out->FUN_0091F9A0(context->MakeString("none"));
            return true;
        }
        switch ((*(unsigned char *)((char *)unk30 + 0x14c) >> 2) & 3)
        {
        case 0:
            out->FUN_0091F9A0(context->MakeString("none"));
            break;
        case 1:
            out->FUN_0091F9A0(context->MakeString("top"));
            break;
        case 2:
            out->FUN_0091F9A0(context->MakeString("bottom"));
            break;
        case 3:
            out->FUN_0091F9A0(context->MakeString("center"));
            break;
        default:
            out->SetType(0);
            break;
        }
        return true;
    case 0x4a:
        if (context->unk78->pad294[0] == 1)
            out->FUN_0091F9D0(unk30->FUN_0092AB50());
        break;
    case 0x4b:
        if (context->unk78->pad294[0] != 1)
            break;
        switch ((*(unsigned char *)((char *)unk30 + 0x14c) >> 2) & 3)
        {
        case 0:
            out->FUN_0091F9A0(context->MakeString("none"));
            break;
        case 1:
            out->FUN_0091F9A0(context->MakeString("top"));
            break;
        case 2:
            out->FUN_0091F9A0(context->MakeString("bottom"));
            break;
        case 3:
            out->FUN_0091F9A0(context->MakeString("center"));
            break;
        default:
            out->SetType(0);
            break;
        }
        return true;
    case 0x4c:
        if (context->unk78->pad294[0] != 1)
            break;
        switch ((*(unsigned char *)((char *)unk30 + 0x14c) >> 4) & 3)
        {
        case 1:
            out->FUN_0091F9A0(context->MakeString("shrink"));
            break;
        case 2:
            out->FUN_0091F9A0(context->MakeString("fit"));
            break;
        default:
            out->FUN_0091F9A0(context->MakeString("none"));
            break;
        }
        break;
    case 0x4d:
        if (context->unk78->pad294[0] == 1)
            out->FUN_0091F9F0((unk58 >> 8) & 1);
        break;
    case 0x4e:
        if (context->unk78->pad294[0] == 1)
            out->FUN_0091F9F0((unk58 >> 9) & 1);
        break;
    case 0x52: {
        if (context->unk78->pad294[0] != 1)
            break;
        char *selection = *(char **)((char *)unk30 + 0x11c);
        if (!selection)
            break;
        out->FUN_0091F9D0(*(unsigned *)(selection + 0x58));
        return true;
    }
    case 0x51: {
        if (context->unk78->pad294[0] != 1)
            break;
        char *selection = *(char **)((char *)unk30 + 0x11c);
        if (!selection)
            break;
        out->FUN_0091F9D0(*(unsigned *)(selection + 0x54));
        return true;
    }
    case 0x54: {
        if (context->unk78->pad294[0] != 1)
            break;
        char *selection = *(char **)((char *)unk30 + 0x11c);
        if (!selection)
            break;
        out->FUN_0091F9D0(*(unsigned *)(selection + 0x60));
        return true;
    }
    case 0x53: {
        if (context->unk78->pad294[0] != 1)
            break;
        char *selection = *(char **)((char *)unk30 + 0x11c);
        if (!selection)
            break;
        out->FUN_0091F9D0(*(unsigned *)(selection + 0x5c));
        return true;
    }
    case 0x55:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9F0((unk58 >> 10) & 1);
        return true;
    case 0x56:
        if (context->unk78->pad294[0] != 1)
            break;
        out->FUN_0091F9F0((unk58 >> 11) & 1);
        return true;
    case 0x5d:
    case 0x67:
        break;
    default:
        if (character->vfF4(property, out, false))
            return true;
        break;
    }
    if (unk80)
    {
        typedef bool(__thiscall * GetMemberFn)(void *, Owner *, const ScaleformStringRef &, GASValue *);
        void *object = unk80 + 0x10;
        return ((GetMemberFn)(*(void ***)object)[6])(object, context, key, out);
    }
    if (key.FUN_0091F920("_global") && context)
    {
        out->FUN_00984200(context->unk78->o290);
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0092FCD0_FUN_0092FCD0.cpp
// FUNCTION: 0x0092FCD0
void FUN_0092FCD0(void **pair, int arg, int data)
{
    if (pair[0])
        ((void(__thiscall *)(void *, void *, int, void *))(*(void ***)pair[0])[1])(pair[0], pair[1], arg, &data);
}

// From src/ThirdParty_Scaleform/0x0092FD10_FUN_0092FD10.cpp
// FUNCTION: 0x0092FD10
int *FUN_0092A6A0Owner::Attach(int *out, char *key)
{
    FUN_009804B0 *p = unk78;
    int *result = ((FUN_009804B0 *)((char *)p + 0x23c))->GetThing(key);
    ++result[3];
    *out = (int)result;
    return out;
}
