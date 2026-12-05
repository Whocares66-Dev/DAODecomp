#include "PCH/ResourcesPCH.h"
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include <wchar.h>
#undef RemoveDirectory
#undef DeleteFile
#undef CopyFile

#include "ECFileAccess/Aliases.h"
#include "EngineServices.h"

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();
template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::push_back(
    const ECFileAccess::DirectoryEntry &);

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(0)
{
}

extern ECBase::ECString g_emptyString;
extern EngineServices *g_services;

namespace ECFileAccess
{
bool __stdcall FindLanguageEntry(const ECBase::ECString *path, void *unused, ECBase::ECString *wanted,
                                 ECBase::ECDynArray<ECBase::ECString> *fallbacks, ECBase::ECString *out);
bool DeleteFile(const ECBase::ECString &path) throw();
bool RemoveDirectory(const ECBase::ECString *path);
bool CopyFile(const ECBase::ECString &source, const ECBase::ECString &destination, bool failIfExists);
bool CreateDirectory(const ECBase::ECString &path, bool recursive);
bool FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern, ECBase::ECList<DirectoryEntry> &files,
               bool sort);
bool FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort);
bool DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d);
} // namespace ECFileAccess

static __forceinline const wchar_t &LastPathCharacter(const ECBase::ECString &path)
{
    unsigned int length = path.size();
    unsigned int index = length - 1;
    if (index <= length)
    {
        return path.c_str()[index];
    }
    return path.c_str()[length];
}

// ECList's constructor for the directory-entry list: the head node, the
// fallback entry, the size
// FUNCTION: 0x00408280
template <>
ECBase::ECList<ECFileAccess::DirectoryEntry>::ECList(ECFileAccess::DirectoryEntry fallback) : defaultValue(fallback)
{
}
