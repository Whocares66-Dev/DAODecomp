#pragma once
// ScreenshotFileList: the list of screenshot files, a list that carries a
// default element (the shape of the library's list-with-default: 0x00408280
// builds the list's head node at +4 with 0x004C5530, sets the count at +8 to 0
// and copy-constructs the default element into +0x10). The constructor
// 0x00624CD0 default-builds that element (a pool string plus three dwords and a
// byte, all zero) and passes it by value (0x30 bytes) to 0x00408280, which is
// unnamed in the library and is the list's own constructor. No virtual
// functions. Only the members the two constructors write are named; the element
// is not proven to be one named class, and no allocation proves the size, so no
// size assert (the default ends at +0x3D).
#include "ECBase/ECString.h"

class ScreenshotFileList
{
  public:
    ScreenshotFileList(); // 0x00624CD0, plain ret

    char pad0[4];                 // +0x00
    void *head;                   // +0x04: the list's head node (0x004C5530)
    unsigned int count;           // +0x08: 0
    char padC[4];                 // +0x0C
    ECBase::ECString defaultText; // +0x10: the default element's string (0x1C bytes)
    char pad2C[4];                // +0x2C: element +0x1C, not written by the constructors
    int defaultUnk20;             // +0x30: default element +0x20, 0
    int defaultUnk24;             // +0x34: default element +0x24, 0
    int defaultUnk28;             // +0x38: default element +0x28, 0
    unsigned char defaultUnk2C;   // +0x3C: default element +0x2C, 0
};
