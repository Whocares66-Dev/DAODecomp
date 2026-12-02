// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "Fesl/FeslUnknown_00427090.h"
#include "Fesl/FeslUnknown_00431CE0.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00435070.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_0041D430.h"
extern Fesl::FeslUnknown_00431810 *DAT_00C1DA20;

#include <string.h>
#include <stdio.h>
// The activation record 0x00433B10 passes to handler 0x12 (the error state).
struct ErrorStateActivation
{
    int a, b, c, d;
    char e;
};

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
struct AccountErrorField
{
    char *name;
    int value;
};

// From src/ThirdParty_Fesl/0x00431D30_FUN_00431D30.cpp
// Calls the global interface, then sends values 7 and 0 to the interface at
// offset 4.
// FUNCTION: 0x00431D30
void Fesl::FeslUnknown_00431CE0::vf20()
{
    DAT_00C1DA20->vf38();
    dispatcher->FUN_0042C430(7, 0);
}

// From src/ThirdParty_Fesl/0x00432550_FUN_00432550.cpp
// FUNCTION: 0x00432550
void Fesl::FeslUnknown_00431810::vf17(bool value)
{
    FeslUnknown_00431AA0 *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf2C(value);
}

// From src/ThirdParty_Fesl/0x00433B10_FUN_00433B10.cpp
// Records an error and notifies the receiver.
// FUNCTION: 0x00433B10
namespace Fesl
{
}
using namespace Fesl;
void Fesl::FeslUnknown_00431AA0::FUN_00433B10(int error, int severity, int category, const char *message)
{
    if (!unk128)
    {
        unk128 = true;
        FeslUnknown_00427090 *system = DAT_00C1D9E4->GetService6();
        if (system)
        {
            int bufferStorage[64];
            unsigned char *buffer = (unsigned char *)bufferStorage;
            buffer[0] = 0;
            memset(buffer + 1, 0, 255);
            FeslUnknown_0041F960 request(buffer, 256);
            int textStorage[32];
            char *text = (char *)textStorage;
            if (!*message)
            {
                text[0] = 0;
                memset(text + 1, 0, 127);
                sprintf(text, "ErrType=%d ErrCode=%d", severity, error);
                system->FUN_004272A0(&request, category, text);
            }
            else
                system->FUN_004272A0(&request, category, message);
            reinterpret_cast<TransactorImpl *>(system->vf00())->FUN_00430720(&request);
        }
        ErrorStateActivation event;
        event.c = error;
        unk84 = 0;
        event.a = 0;
        event.b = severity;
        event.d = 0;
        event.e = 0;
        FUN_0042C430(0x12, (int)&event);
        session->FUN_00433A90();
        unk12A = 0;
    }
}

// From src/ThirdParty_Fesl/0x00433F90_FUN_00433F90.cpp
// Reads fields, reports a result, and frees the copied field names.
// FUNCTION: 0x00433F90
int __fastcall FUN_00433F90(Fesl::FeslUnknown_004311C0 *self, void *, Stub *volatile input)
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
    AccountErrorField pairs[32];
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
    Fesl::FeslUnknown_00431AA0 *dispatcher = static_cast<Fesl::FeslUnknown_00431AA0 *>(self->dispatcher);
    Fesl::FeslUnknown_00433210 *target =
        dispatcher->overrideListeners ? dispatcher->overrideListeners : &dispatcher->listeners;
    ((void(__thiscall *)(Fesl::FeslUnknown_00433210 *, Callback, int, int, void *))FUN_004380E0)(
        target, FUN_00437BA0, input->GetDword_0x20(), count, pairs);
    for (int i = 0; i < count; ++i)
        Fesl::Allocator::GetInstance()->vf08_Free(names[i], 2);
    return 0x15;
}
