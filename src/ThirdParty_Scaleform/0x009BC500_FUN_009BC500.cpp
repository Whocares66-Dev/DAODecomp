#include "gfx/GMemory.h"
#include <windows.h>
struct RefData
{
    unsigned size;
    int unk4;
    LONG refs;
    char data[1];
};
struct RefObj
{
    int unk0, unk4, unk8, refs;
    void FUN_009802B0();
    __forceinline void Release()
    {
        --refs;
        if (refs == 0)
            FUN_009802B0();
    }
};
class GASEnvironment;
class GASValue
{
  public:
    int *FUN_00983980(int *, GASEnvironment *, int) const;
};
class RCPtr
{
  public:
    void FUN_0090F880(RefData **);
    void FUN_0090F970(const char *);
};
int **__fastcall FUN_0090F280(int **);
void __fastcall FUN_0090FC30(RefData **);
class GString
{
  public:
    RefData *p;
    void FUN_0090F6E0(const char *);
};
void FUN_00930AD0(const char *, unsigned, RefData **);
class MemberVisitor
{
  public:
    int unk0;
    GASEnvironment *env;
    RCPtr *output;
    void FUN_009BC500(char ***, GASValue *, int);
};
// Converts a member name and value to escaped text and appends them.
// FUNCTION: 0x009BC500
void MemberVisitor::FUN_009BC500(char ***name, GASValue *value, int unused)
{
    GString key;
    RefData *escaped;
    FUN_0090F280((int **)&key.p);
    FUN_0090F280((int **)&escaped);
    key.FUN_0090F6E0(**name);
    FUN_00930AD0(key.p->data, key.p->size & 0x7fffffff, &escaped);
    output->FUN_0090F880(&escaped);
    output->FUN_0090F970("=");
    FUN_0090FC30(&escaped);
    int *result = value->FUN_00983980((int *)&name, env, -1);
    key.FUN_0090F6E0(*(char **)*result);
    RefObj *temp = (RefObj *)name;
    temp->Release();
    FUN_00930AD0(key.p->data, key.p->size & 0x7fffffff, &escaped);
    output->FUN_0090F880(&escaped);
    output->FUN_0090F970("&");
    RefData *p = escaped;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
        GMemory::Free(p);
    p = key.p;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
        GMemory::Free(p);
}
