struct FreeListOwner;

struct RefObj
{
    const char *text;
    FreeListOwner *manager;
    RefObj *lowerCase;
    int refCount;
    unsigned flags;
    unsigned length;
    void FUN_009802B0();

    __forceinline bool DropReference()
    {
        int *count = &refCount;
        return --*count == 0;
    }
};

struct ScaleformStringRef
{
    RefObj *node;
};

#include <GASGlobalContext.h>

bool __fastcall FUN_0097EAA0(M298 *, void *, const ScaleformStringRef &, unsigned char *, bool);

struct GFxASCharacter
{
#define SLOT(n) virtual void vf##n();
    SLOT(00)
    SLOT(04)
    SLOT(08) SLOT(0C) SLOT(10) SLOT(14) SLOT(18) SLOT(1C) SLOT(20) SLOT(24) SLOT(28) SLOT(2C) SLOT(30) SLOT(34) SLOT(38)
        SLOT(3C) SLOT(40) SLOT(44) SLOT(48) SLOT(4C) SLOT(50) SLOT(54) SLOT(58) SLOT(5C) SLOT(60) SLOT(64) SLOT(68)
            SLOT(6C) SLOT(70) SLOT(74) SLOT(78) SLOT(7C) SLOT(80) SLOT(84) SLOT(88) SLOT(8C) SLOT(90) SLOT(94) SLOT(98)
                SLOT(9C) SLOT(A0) SLOT(A4)
#undef SLOT
                    virtual GASGlobalContext *FUN_0097BA10();
    int FUN_0097ED00(const ScaleformStringRef &key);
};

struct RefHolder
{
    RefObj *node;
};

bool FUN_0097BA20(const ScaleformStringRef &key, RefHolder *normalized);

// Returns the standard member index for a property name, or -1 if lookup fails.
// FUNCTION: 0x0097ED00
int GFxASCharacter::FUN_0097ED00(const ScaleformStringRef &key)
{
    unsigned char member = 0xff;
    const ScaleformStringRef &initial = *(const ScaleformStringRef *)&FUN_0097BA10()->m10;
    RefObj *retained = initial.node;
    ++retained->refCount;
    RefHolder normalized = {retained};
    bool found = FUN_0097BA20(key, &normalized);
    RefObj *node = normalized.node;
    if (found)
    {
        GASGlobalContext *context = FUN_0097BA10();
        FUN_0097EAA0(&context->m298, &member, key, &member, node->length == 0);
    }
    bool last = node->DropReference();
    int value = static_cast<signed char>(member);
    if (last)
        node->FUN_009802B0();
    return value;
}
