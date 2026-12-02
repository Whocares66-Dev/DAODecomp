#include "gfx/GMemory.h"
#include <string.h>

class GASMouseCtorFunctionTextRef
{
  public:
    int value;
    bool FUN_0091F920(const char *);
};

#pragma pack(push, 4)
class GASValue;
class GASMouseCtorFunctionValue
{
  public:
    unsigned char type, unk1, unk2, unk3;
    double number;
    void FUN_00983360();
    void FUN_00983480(const GASValue &);
};
class GASValue
{
  public:
    unsigned char type, unk1, unk2, unk3;
    double number;
    int extra;
    GASValue(int *);
    void FUN_00983ED0(const GASValue *);
};
#pragma pack(pop)

class GASMouseCtorFunctionType
{
  public:
    void Set(double);
};

void FUN_009BF800();

void FUN_009BFA00();

void FUN_009BF500();

class GASObject
{
  public:
    int pad[16];
    bool vfunction7(char *, GASMouseCtorFunctionTextRef *, GASValue *);
};

class GASMouseCtorFunction : public GASObject
{
  public:
    GASValue field40;
    bool GetMember(char *, GASMouseCtorFunctionTextRef *, GASValue *);
};

struct GASMouseCtorFunctionEntry
{
    int *ptr;
    int unk4;
};

class GASMouseCtorFunctionArrayData
{
  public:
    GASMouseCtorFunctionEntry *data;
    unsigned unk4, unk8;
    void FUN_00924580(unsigned);
};

struct RefNode
{
    int pad0[3];
    int refCount;
    void FUN_009802B0();
};

struct GASMouseCtorFunctionHolder
{
    int pad0[3];
    RefNode *node;
};

struct Arg4
{
    GASMouseCtorFunctionHolder *FUN_0097DC20();
};

struct Target
{
    int pad[13];
    void FUN_009C0300(int a, int b, int c, RefNode **p, int d, int e);
};

struct Sec
{
    void Call(int a, int b, int c, Arg4 *d);
};

#define TGT (reinterpret_cast<Target *>(reinterpret_cast<char *>(this) - 0x34))

// From src/ThirdParty_Scaleform/0x009BFB40_FUN_009BFB40.cpp
// FUNCTION: 0x009BFB40
bool GASMouseCtorFunction::GetMember(char *context, GASMouseCtorFunctionTextRef *name, GASValue *result)
{
    char *data = *(char **)(context + 0x78);
    if (data[0x294] == 1)
    {
        int key = name->value;
        if (key == *(int *)(data + 0x1f4))
        {
            result->FUN_00983ED0(&field40);
            return true;
        }
        if (key == *(int *)(data + 0x1f8))
        {
            if (result->type >= 5)
                ((GASMouseCtorFunctionValue *)result)->FUN_00983360();
            result->number = 1.0;
            result->type = 3;
            return GASObject::vfunction7(context, name, result);
        }
        if (key == *(int *)(data + 0x1fc))
        {
            if (result->type >= 5)
                ((GASMouseCtorFunctionValue *)result)->FUN_00983360();
            result->number = 2.0;
            result->type = 3;
            return GASObject::vfunction7(context, name, result);
        }
        if (key == *(int *)(data + 0x200))
            ((GASMouseCtorFunctionType *)result)->Set(3.0);
        else if (key == *(int *)(data + 0x204))
            ((GASMouseCtorFunctionType *)result)->Set(0.0);
        else if (key == *(int *)(data + 0x208))
            ((GASMouseCtorFunctionType *)result)->Set(1.0);
        else if (key == *(int *)(data + 0x20c))
            ((GASMouseCtorFunctionType *)result)->Set(2.0);
        else if (name->FUN_0091F920("getTopMostEntity"))
        {
            int temp[4];
            ((GASMouseCtorFunctionValue *)result)
                ->FUN_00983480(((GASValue *)temp)->GASValue::GASValue((int *)FUN_009BF800));
            if (((GASMouseCtorFunctionValue *)temp)->type >= 5)
                ((GASMouseCtorFunctionValue *)temp)->FUN_00983360();
            return true;
        }
        else if (name->FUN_0091F920("getPosition"))
        {
            int temp[4];
            ((GASMouseCtorFunctionValue *)result)
                ->FUN_00983480(((GASValue *)temp)->GASValue::GASValue((int *)FUN_009BFA00));
            if (((GASMouseCtorFunctionValue *)temp)->type >= 5)
                ((GASMouseCtorFunctionValue *)temp)->FUN_00983360();
            return true;
        }
        else if (name->FUN_0091F920("getButtonsState"))
        {
            int temp[4];
            ((GASMouseCtorFunctionValue *)result)
                ->FUN_00983480(((GASValue *)temp)->GASValue::GASValue((int *)FUN_009BF500));
            if (((GASMouseCtorFunctionValue *)temp)->type >= 5)
                ((GASMouseCtorFunctionValue *)temp)->FUN_00983360();
            return true;
        }
    }
    return GASObject::vfunction7(context, name, result);
}

// Forwards a call to FUN_009C0300 with constant 0x5d, wrapping the argument's
// node in a ref pointer.
// FUNCTION: 0x009C06C0
void Sec::Call(int a, int b, int c, Arg4 *d)
{
    if (d)
    {
        RefNode *r = d->FUN_0097DC20()->node;
        r->refCount++;
        RefNode *tmp = r;
        TGT->FUN_009C0300(a, b, 0x5d, &tmp, c, 0);
        if (--r->refCount == 0)
            r->FUN_009802B0();
    }
    else
    {
        TGT->FUN_009C0300(a, b, 0x5d, 0, c, 0);
    }
}
