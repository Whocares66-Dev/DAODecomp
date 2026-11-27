// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0042C430.h"

extern float DAT_00AE1998;
extern Fesl::FeslHandlerNode* DAT_00BF149C;

// Scalar deleting destructor emitted for the callback dispatcher.
// FUNCTION: 0x0042EB70 Fesl::FeslUnknown_0042C430::`scalar deleting destructor'

// FUNCTION: 0x0042EF70 Fesl::FeslUnknown_0042C430::FeslUnknown_0042C430
Fesl::FeslUnknown_0042C430::FeslUnknown_0042C430()
{
    table.unk10 = 1.0f;
    table.unk14 = DAT_00AE1998;
    table.bucketCount = 1;
    table.buckets = &DAT_00BF149C;
    table.count = 0;
    table.unk18 = 0;
    activeHandler = 0;
    unk28 = -1;
}
