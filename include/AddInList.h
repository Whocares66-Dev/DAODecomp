#pragma once
// AddInList: the installed add-ins as a dynamic array of AddInRecord (0x2A4
// bytes each). WriteToSave 0x005F03D0 uses `this` as the array itself: first at
// +4, last at +8 (it divides their difference by 0x2A4, `imul 0x60F25DEB`), and
// reads the elements through ECDynArray<AddInRecord>'s GetCount 0x00474FB0 and
// At. It adds no member of its own that the exe proves, so it is the array (VC8
// vector layout, 0x10 bytes); no allocation proves the size, so no size assert.
// No virtual functions.
#include "ECBase/ECDynArray.h"
#include "AddInRecord.h"

class AddInList : public ECBase::ECDynArray<AddInRecord>
{
  public:
    // Writes each record whose byte +0x15D is set (and, when +0x15E is set,
    // +0x15F too) into the save's root struct list 0x3E86, its strings under the
    // ids 0x4024..; returns 1, also when there is no save or no list.
    int WriteToSave(); // 0x005F03D0, plain ret
};
