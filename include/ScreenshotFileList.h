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

#include <list>
#include <stddef.h>

struct ScreenshotFileEntry
{
    ECBase::ECString text;
    char pad1C[4];
    int unk20, unk24;
    int unk28;
    unsigned char unk2C;
    ScreenshotFileEntry() : unk20(0), unk24(0), unk28(0), unk2C(0)
    {
    }
};

class ScreenshotFileList
{
  public:
    explicit ScreenshotFileList(ScreenshotFileEntry fallback = ScreenshotFileEntry()); // 0x00408280
    std::list<ScreenshotFileEntry> files;
    char padC[4];
    ScreenshotFileEntry fallback; // +0x10
};

typedef char ScreenshotFileEntry_size[sizeof(ScreenshotFileEntry) == 0x30 ? 1 : -1];
typedef char ScreenshotFileList_default_offset[offsetof(ScreenshotFileList, fallback) == 0x10 ? 1 : -1];
