#include "PCH/ResourcesPCH.h"
#include "ECFileAccess/DirectoryEntry.h"

// FUNCTION: 0x00401C50
ECFileAccess::DirectoryEntry::DirectoryEntry()
{
    lastWriteTime = 0;
    fileSize = 0;
    isDirectory = 0;
}
