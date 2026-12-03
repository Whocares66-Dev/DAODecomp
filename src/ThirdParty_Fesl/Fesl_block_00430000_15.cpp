// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
struct FeslTarget
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void Slot20();
};
struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};
struct FeslOuter
{
    int unk0;
    FeslInner *inner;
    void Forward();
};

#include <string.h>
struct FeslEntry
{
    char pad0[0x80];
    char code[12];
    char value;
};
struct List
{
    virtual unsigned Count() = 0;
    virtual FeslEntry *Get(unsigned) = 0;
};
struct FeslData
{
    char pad0[0x120];
    char code[4];
    char pad124[0x218];
    char value;
};
struct FeslContext
{
    List *list;
    char pad4[8];
    FeslData *data;
};
struct Message
{
    int a, b;
    int c[32];
    int d[8];
    int e[256];
    int f;
    int g;
    int code;
    int h;
    int i;
};
struct Service
{
    virtual void unused() = 0;
    virtual void Send(int, Message *) = 0;
    char pad4[0x78];
    FeslContext *context;
};
struct FeslObject
{
    int unk0;
    Service *service;
    void FUN_004328C0(const char *);
};

// From src/ThirdParty_Fesl/0x00432660_FUN_00432660.cpp
// Forwards to virtual slot 20 of the target held by the inner object, if there
// is one.
// FUNCTION: 0x00432660
void FeslOuter::Forward()
{
    FeslInner *p = inner;
    if (p != 0)
        p->target->Slot20();
}

// From src/ThirdParty_Fesl/0x004328C0_FUN_004328C0.cpp
// Copies a code, looks up its associated value, and sends an update.
// FUNCTION: 0x004328C0
void FeslObject::FUN_004328C0(const char *code)
{
    FeslData *data = service->context->data;
    char *dst = data->code;
    if (!code)
        *dst = 0;
    else
        strncpy(dst, code, 4);
    List *list = service->context->list;
    for (unsigned i = 0; i < list->Count(); ++i)
    {
        FeslEntry *entry = list->Get(i);
        if (strcmp(code, entry->code) == 0)
        {
            data->value = entry->value;
            break;
        }
    }
    Message msg;
    msg.a = 4;
    msg.b = 2;
    *(char *)&msg.c = 0;
    *(char *)&msg.d = 0;
    *(char *)&msg.e = 0;
    *(char *)&msg.f = 0;
    if (code)
        strncpy((char *)&msg.code, code, 4);
    else
        *(char *)&msg.code = 0;
    msg.g = 1;
    *(char *)&msg.h = 0;
    msg.i = 0;
    service->Send(10, &msg);
}
