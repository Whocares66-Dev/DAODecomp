// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0042F830.h"

#include "Fesl/Allocator.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator* DAT_00C1D9E0;
extern Fesl::FeslUnknown_0042F830* DAT_00C1D9E4;
extern Fesl::TitleParameters* DAT_00C1DA08;

// FUNCTION: 0x0042F920
Fesl::TitleParameters* Fesl::FeslUnknown_0042F830::GetTitleParameters()
{
    return DAT_00C1DA08;
}

// FUNCTION: 0x0042F940
void* Fesl::FeslUnknown_0042F830::GetService2()
{
    return services[2];
}

// FUNCTION: 0x0042F960
void* Fesl::FeslUnknown_0042F830::GetService7()
{
    return services[7];
}

// FUNCTION: 0x0042F970
void* Fesl::FeslUnknown_0042F830::GetService9()
{
    return services[9];
}

// FUNCTION: 0x0042F9A0
void* Fesl::FeslUnknown_0042F830::GetService14()
{
    return services[14];
}

// FUNCTION: 0x0042F9B0
void* Fesl::FeslUnknown_0042F830::GetService17()
{
    return services[17];
}

// FUNCTION: 0x0042F9D0
void* Fesl::FeslUnknown_0042F830::GetManager1()
{
    return managers[1];
}

// FUNCTION: 0x0042F9E0
void* Fesl::FeslUnknown_0042F830::GetManager3()
{
    return managers[3];
}

// FUNCTION: 0x0042F9F0
void* Fesl::FeslUnknown_0042F830::GetManager4()
{
    return managers[4];
}

// FUNCTION: 0x0042FA00
void* Fesl::FeslUnknown_0042F830::GetManager5()
{
    return managers[5];
}

// FUNCTION: 0x0042FA10
void* Fesl::FeslUnknown_0042F830::GetManager8()
{
    return managers[8];
}

// FUNCTION: 0x00430B10
Fesl::FeslUnknown_0042F830* FUN_00430B10()
{
    if (!DAT_00C1D9E4) {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        void* memory;
        if (DAT_00C1D9E0)
            memory = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::FeslUnknown_0042F830), 0);
        else
            memory = malloc(sizeof(Fesl::FeslUnknown_0042F830));
        if (memory)
            DAT_00C1D9E4 = new (memory) Fesl::FeslUnknown_0042F830;
        else
            DAT_00C1D9E4 = 0;
    }
    return DAT_00C1D9E4;
}
