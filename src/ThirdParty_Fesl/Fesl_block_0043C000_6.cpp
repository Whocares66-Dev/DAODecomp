// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00437050.h"
#include <string.h>

struct FeslStorage
{
    FeslStorage *FUN_0042A250(char *first, char *last);
};
struct Input;
struct Fesl43C6Owner
{
    Fesl43C6Owner *FUN_0043C190(const Input *other);
};
__forceinline void copyFields(char *output, const char *input)
{
    ((Fesl43C6Owner *)output)->FUN_0043C190((const Input *)input);
    strcpy(output + 0x3c, input + 0x3c);
    *(int *)(output + 0x5c) = *(const int *)(input + 0x5c);
    *(int *)(output + 0x60) = *(const int *)(input + 0x60);
    *(int *)(output + 0x64) = *(const int *)(input + 0x64);
    *(Fesl::FeslDateTime *)(output + 0x68) = *(const Fesl::FeslDateTime *)(input + 0x68);
    *(output + 0x74) = *(input + 0x74);
}

static __forceinline TransactorImpl *Transactions()
{
    Fesl::AchievementService *service = static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<TransactorImpl *>(service->vf00()) : 0;
}

// From src/ThirdParty_Fesl/0x0043CBE0_FUN_0043CBE0.cpp
// Copies a range of Fesl records to the destination.
// FUNCTION: 0x0043CBE0
char *FUN_0043CBE0(char *first, char *last, char *dest)
{
    if (first != last)
    {
        char *output = dest + 0x10;
        char *text = first + 0x4c;
        do
        {
            if (first != dest)
                ((FeslStorage *)dest)->FUN_0042A250(*(char **)first, *(char **)(text - 0x48));
            copyFields(output, text - 0x3c);
            dest += 0x88;
            first += 0x88;
            output += 0x88;
            text += 0x88;
        } while (first != last);
    }
    return dest;
}

// From src/ThirdParty_Fesl/0x0043CDA0_FUN_0043CDA0.cpp
// FUNCTION: 0x0043CDA0
Fesl::FeslUnknown_00437050::FeslUnknown_00437050()
{
    if (Transactions())
    {
        Transactions()->FUN_0042E390(this);
    }
    name[0] = 0;
}
