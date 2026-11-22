#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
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
