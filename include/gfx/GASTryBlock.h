#ifndef INC_GASTRYBLOCK_H
#define INC_GASTRYBLOCK_H

#include "GTypes.h"

// Saved by ActionTry (0x8F) for exception handling and finally blocks.
struct GASTryBlock
{
    const UByte *pActionData;
    int StartPc;
    UInt StackTop;

    GASTryBlock() : StackTop(0)
    {
    }
};

#endif
