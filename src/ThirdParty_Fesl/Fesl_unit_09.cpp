// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TitleParametersImpl.h"
#include "ServiceHubImpl.h"
struct FeslObject
{
    int FUN_0042E1F0(int a, int b, int c, int d, int e);
};
void FUN_0042E130();

// Forwards five arguments to the lazily initialized Fesl object.
// From src/ThirdParty_Fesl/0x0042ECA0_FUN_0042ECA0.cpp
// FUNCTION: 0x0042ECA0
int FUN_0042ECA0(int a, int b, int c, int d, int e)
{
    if (reinterpret_cast<FeslObject *>(DAT_00C1DA08) == 0)
    {
        FUN_0042E130();
    }
    FeslObject *object = reinterpret_cast<FeslObject *>(DAT_00C1DA08);
    object->FUN_0042E1F0(a, b, c, d, e);
    return (int)object;
}

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslFields;
struct FeslU09OnlineFeatures;
typedef void(__thiscall *Callback)(void *, int);
typedef void (__thiscall FeslU09OnlineFeatures::*MemberCallback)(void *, int);
struct FeslGroupList
{
    FeslGroupList *next;
    FeslGroupList *prev;
    ~FeslGroupList();
};
struct FeslU09Type
{
    int data[16];
    FeslU09Type();
    void Init();
};
struct FeslU09Class
{
    void FUN_00433700(FeslFields *, FeslU09OnlineFeatures *, MemberCallback, int, int);
};
struct Service
{
    virtual FeslU09Class *get();
    virtual void f4();
    virtual void f8();
    virtual void f12();
    virtual void make(FeslU09Type *, int, int, int, int, int);
};
struct Error
{
};
int __fastcall FUN_00437650(Error *, int, int);
struct Manager
{
    virtual void f0();
    virtual void f4();
    virtual void f8();
    virtual void fc();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual Error *error();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual Service *service();
};
struct FeslU09State
{
    virtual void f0();
    virtual void f4();
    virtual int state();
};
FeslU09State *FUN_0041E260();
void __fastcall FUN_00438090(int *, int, Callback, int);
void __fastcall FUN_00437650_dummy();
void FUN_00432020(void *, int);
struct FeslU09OnlineFeatures
{
    char pad[0x94];
    FeslGroupList groups;
    int unk9c;
    int unka0[16];
    void FUN_0043BE50(int, int, int, int);
    void FUN_0043AF50(void *, int);
};
// Clears the pending list and starts a request when the service is ready.
// From src/ThirdParty_Fesl/0x0043BE50_FUN_0043BE50.cpp
// FUNCTION: 0x0043BE50
void FeslU09OnlineFeatures::FUN_0043BE50(int a, int b, int c, int d)
{
    FeslGroupList *p = &groups;
    p->~FeslGroupList();
    p->next = p;
    p->prev = p;
    do
    {
        if (!FUN_0041E260())
            break;
        if (FUN_0041E260()->state() == 5 || FUN_0041E260()->state() == 4)
        {
            FeslU09Type request;
            reinterpret_cast<Manager *>(DAT_00C1D9E4)->service()->make(&request, a, b, c, d, 0);
            reinterpret_cast<Manager *>(DAT_00C1D9E4)->service()->get()->FUN_00433700((FeslFields *)&request, this,
                                                         &FeslU09OnlineFeatures::FUN_0043AF50, 0, 10000);
            request.Init();
            return;
        }
    } while (false);
    Error *e = reinterpret_cast<Manager *>(DAT_00C1D9E4)->error();
    ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(unka0, (Callback)FUN_00432020,
                                                             ((int(__thiscall *)(Error *, int))FUN_00437650)(e, -707));
}
