#pragma once
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/FileAccess.h"

namespace ECFileAccess
{
bool __cdecl CreateDirectory(const ECBase::ECString &path, bool recursive); // 0x004C9010
bool __cdecl FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                       ECBase::ECList<DirectoryEntry> &files, bool sort);                                  // 0x004C97C0
bool __cdecl FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort); // 0x004C9A90
} // namespace ECFileAccess
