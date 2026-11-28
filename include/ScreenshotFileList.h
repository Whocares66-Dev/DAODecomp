#pragma once
// GUIScreenshots::RefreshData (0x00721C30) passes this list to ECFileAccess::FindFiles.
// The default constructor closure (0x00624CD0) passes a zero-initialized entry
// by value to 0x00408280, which initializes the list and copies its fallback to +0x10.
// FindFiles (0x004C97C0) stores the last write time in seconds since the Unix epoch,
// the low 32 bits of the file size, and the directory attribute.
#include "ECBase/ECString.h"

#include <list>
#include <stddef.h>

struct ScreenshotFileEntry
{
    ECBase::ECString text;
    char pad1C[4];
    unsigned int lastWriteTimeLow;
    unsigned int lastWriteTimeHigh;
    unsigned int fileSize;
    bool isDirectory;
    ScreenshotFileEntry() : lastWriteTimeLow(0), lastWriteTimeHigh(0), fileSize(0), isDirectory(false)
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
