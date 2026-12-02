struct InterfaceA
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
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
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6c();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7c();
    virtual void f80();
    virtual void f84();
    virtual void f88();
    virtual void f8c();
    virtual void f90();
    virtual void f94();
    virtual void f98();
};
struct InterfaceB
{
    virtual void f00();
    virtual void f04(int, int);
};
extern InterfaceA *DAT_00C1DA20;
struct FeslObject
{
    int unk0;
    InterfaceB *unk4;
    void FUN_00431D30();
};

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
    virtual void Forward(int arg);
};

struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};

struct FeslHolder
{
    int unk0;
    FeslInner *inner;
    // Forwards the argument to virtual slot 11 of the inner object's target, if
    // any.
    void FUN_00432550(int arg);
};

#include <string.h>
#include <stdio.h>
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
};
struct FUN_004244C0_Class
{
    void Init();
};
struct FeslSessionData
{
    void FUN_00433A90();
};
struct Event
{
    int a, b, c, d;
    char e;
};
struct FUN_00433B10_Class
{
    virtual void v0();
    virtual void OnEvent(int, Event *);
    char pad[0x7c - 4];
    FeslSessionData *holder;
    char pad80[4];
    char unk84;
    char pad85[0x128 - 0x85];
    char unk128;
    char unk129;
    char unk12a;
    void FUN_00433B10(int, int, int, char *);
};
struct Result
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void *);
};
struct Service
{
    virtual Result *v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(FeslFields *, int, char *);
};
struct Manager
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual Service *v27();
};
extern Manager *DAT_00C1D9E4;

struct Fields
{
    void *input;
    int unk4;
};
bool __fastcall FUN_00421970(Fields *, void *, char *, int *, int);
int FUN_0041E7E0(int, int, int);
#include "Stub.h"
#include "Fesl/Allocator.h"
typedef void (*Callback)();
void FUN_00437BA0();
void __fastcall FUN_004380E0(int *, void *, Callback, int, int, void *);
struct Pair
{
    char *name;
    int value;
};

// From src/ThirdParty_Fesl/0x00431D30_FUN_00431D30.cpp
// Calls the global interface, then sends values 7 and 0 to the interface at
// offset 4.
// FUNCTION: 0x00431D30
void FeslObject::FUN_00431D30()
{
    DAT_00C1DA20->f98();
    unk4->f04(7, 0);
}

// From src/ThirdParty_Fesl/0x00432550_FUN_00432550.cpp
// FUNCTION: 0x00432550
void FeslHolder::FUN_00432550(int arg)
{
    FeslInner *i = inner;
    if (i != 0)
        i->target->Forward(arg);
}

// From src/ThirdParty_Fesl/0x00433B10_FUN_00433B10.cpp
// Records an error and notifies the receiver.
// FUNCTION: 0x00433B10
void FUN_00433B10_Class::FUN_00433B10(int a, int b, int c, char *message)
{
    if (!unk128)
    {
        unk128 = 1;
        Service *service = DAT_00C1D9E4->v27();
        if (service)
        {
            int bufferStorage[64];
            unsigned char *buffer = (unsigned char *)bufferStorage;
            buffer[0] = 0;
            memset(buffer + 1, 0, 255);
            FeslFields fields;
            fields.FUN_00424460(buffer, 256);
            int textStorage[32];
            char *text = (char *)textStorage;
            if (!*message)
            {
                text[0] = 0;
                memset(text + 1, 0, 127);
                sprintf(text, "ErrType=%d ErrCode=%d", b, a);
                service->v5(&fields, c, text);
            }
            else
                service->v5(&fields, c, message);
            service->v0()->v3(&fields);
            ((FUN_004244C0_Class *)&fields)->Init();
        }
        Event event;
        event.c = a;
        unk84 = 0;
        event.a = 0;
        event.b = b;
        event.d = 0;
        event.e = 0;
        OnEvent(0x12, &event);
        holder->FUN_00433A90();
        unk12a = 0;
    }
}

// From src/ThirdParty_Fesl/0x00433F90_FUN_00433F90.cpp
// Reads fields, reports a result, and frees the copied field names.
// FUNCTION: 0x00433F90
int __fastcall FUN_00433F90(int ***self, void *, Stub *volatile input)
{

    int count;
    int value;
    Fields fields;
    fields.unk4 = 0;
    fields.input = input;
    count = 0;
    value = 0;
    struct Buffer
    {
        int data[32];
    } buffer;
    char *name = (char *)&buffer;
    char *names[32];
    Pair pairs[32];
    while (((bool(__thiscall *)(Fields *, char *, int *, int))FUN_00421970)(&fields, name, &value, 128))
    {
        int length = strlen(name);
        char *copy = (char *)Fesl::Allocator::GetInstance()->vf07_Allocate(length + 1, 2);
        names[count] = copy;
        {
            char *src = name;
            char *dst = copy;
            char c;
            do
            {
                c = *src++;
                *dst++ = c;
            } while (c);
        }
        pairs[count].name = copy;
        pairs[count].value = value;
        if (++count >= 32)
            break;
    }
    unsigned code = input->GetDword_0x20();
    if (code == 0xa0 || code == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, code);
    int **context = self[1];
    int *target = context[0x70 / 4] ? context[0x70 / 4] : (int *)&context[0x30 / 4];
    ((void(__thiscall *)(int *, Callback, int, int, void *))FUN_004380E0)(target, FUN_00437BA0, input->GetDword_0x20(),
                                                                          count, pairs);
    for (int i = 0; i < count; ++i)
        Fesl::Allocator::GetInstance()->vf08_Free(names[i], 2);
    return 0x15;
}
