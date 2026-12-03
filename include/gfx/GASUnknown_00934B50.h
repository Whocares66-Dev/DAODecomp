#ifndef INC_GASUNKNOWN_00934B50_H
#define INC_GASUNKNOWN_00934B50_H

#include "GTypes.h"

// Element of the array at GASEnvironment+0xB4: 12 bytes, trivial destructor,
// its default constructor clears only the third word (garray resize
// 0x00934B50).
struct GASUnknown_00934B50
{
    const unsigned char *pActionData;
    int StartPc;
    UInt StackTop;

    GASUnknown_00934B50() : StackTop(0)
    {
    }
};

#endif
