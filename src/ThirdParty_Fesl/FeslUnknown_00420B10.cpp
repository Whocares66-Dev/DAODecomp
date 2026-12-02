// FLAGS: /O2 /Ob2 /Oy /GS /EHsc /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00420B10.h"
#include <string.h>

extern int DAT_00C1DA0C;

namespace Fesl
{

// Clears the cached state.
// FUNCTION: 0x0042A090 Fesl::FeslUnknown_00420B10::`scalar deleting destructor'
// FUNCTION: 0x0041E270 Fesl::FeslUnknown_0041E270::`scalar deleting destructor'
// FUNCTION: 0x00425580
FeslUnknown_00420B10::~FeslUnknown_00420B10()
{
    unk04[0] = 0;
    unk88 = 0;
    unk90 = 0;
    unk94 = 0;
    unkB8 = 0;
    active = 0;
    memset(unk9C, 0, sizeof(unk9C));
}

// FUNCTION: 0x00420B10
void FeslUnknown_00420B10::FUN_00420B10(int first, int second)
{
    if (!(unk90 | unk94))
    {
        unk90 = first;
        unk94 = second;
    }
}

// FUNCTION: 0x00420B40
unsigned char FeslUnknown_00420B10::FUN_00420B40(unsigned int *out)
{
    if (out != 0 && unkB8 != 0)
    {
        memcpy(out, &unkB0, sizeof(unkB0));
    }
    return unkB8;
}

// FUNCTION: 0x00420B70
unsigned char FeslUnknown_00420B10::FUN_00420B70(unsigned *out)
{
    if (out != 0 && active != 0)
        memcpy(out, data, 36);
    return active;
}

// FUNCTION: 0x00420BA0
int FeslUnknown_00420B10::FUN_00420BA0(int index) const
{
    return 0 < unk9C[index];
}

// FUNCTION: 0x00425500
FeslUnknown_00420B10::FeslUnknown_00420B10()
{
    unk04[0] = 0;
    unk88 = 0;
    unk90 = 0;
    unk94 = 0;
    unkB8 = 0;
    active = 0;
    memset(unk9C, 0, sizeof(unk9C));
    unk98 = DAT_00C1DA0C;
    DAT_00C1DA0C = DAT_00C1DA0C + 1;
}

// FUNCTION: 0x00425560
unsigned __int64 FeslUnknown_00420B10::GetUnk88() const
{
    return unk88;
}

// FUNCTION: 0x00425570
unsigned __int64 FeslUnknown_00420B10::GetUnkB0() const
{
    return unkB0;
}

// FUNCTION: 0x004255D0
void FeslUnknown_00420B10::FUN_004255D0(const char *source, int first, int second)
{
    if (!unk04[0])
    {
        if (!source)
            unk04[0] = 0;
        else
            strncpy(unk04, source, 0x80);
    }
    if (!unk88)
    {
        unsigned *pair = reinterpret_cast<unsigned *>(&unk88);
        pair[0] = first;
        pair[1] = second;
    }
}

} // namespace Fesl

int DAT_00C1DA0C;
