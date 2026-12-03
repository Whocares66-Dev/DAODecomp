#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include <wchar.h>
#undef RemoveDirectory
#undef DeleteFile
#undef CopyFile

template <> __forceinline std::pair<ECBase::ECString, ECBase::ECString>::pair() : first(), second()
{
}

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

__declspec(noinline) ECFileAccess::Aliases *__fastcall GetServiceAliases(EngineServices *services)
{
    return services->aliases;
}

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

// FUNCTION: 0x00409EA0
bool __stdcall ECFileAccess::FindLanguageEntry(const ECBase::ECString *path, void *unused, ECBase::ECString *wanted,
                                               ECBase::ECDynArray<ECBase::ECString> *fallbacks, ECBase::ECString *out)
{
    ECBase::ECList<DirectoryEntry> files((DirectoryEntry()));
    if (FindAllFiles(path, &files, false))
    {
        ECBase::ECList<DirectoryEntry>::Cursor it;
        DirectoryEntry current;
        current = *files.front(&it);
        while (it.second)
        {
            if (current.name.EqualsNoCase(*wanted))
            {
                *out = current.name;
                return true;
            }
            current = *files.GetNext(&it);
        }

        for (unsigned i = 0; i < fallbacks->size(); ++i)
        {
            current = *files.front(&it);
            while (it.second)
            {
                if (current.name.EqualsNoCase((*fallbacks)[i]))
                {
                    *out = current.name;
                    return false;
                }
                current = *files.GetNext(&it);
            }
        }

        current = *files.front(&it);
        *out = current.name;
        return false;
    }

    *out = g_emptyString;
    return false;
}

// FUNCTION: 0x004C0010
ECFileAccess::Aliases *ECFileAccess::Aliases::Get()
{
    EngineServices *services = g_services;
    if (services != 0)
    {
        return GetServiceAliases(services);
    }
    return 0;
}

// FUNCTION: 0x004C8F60
bool ECFileAccess::DeleteFile(const ECBase::ECString &path) throw()
{
    if (DeleteFileW(path.c_str()))
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x004C8F90
bool ECFileAccess::RemoveDirectory(const ECBase::ECString *path)
{
    if (RemoveDirectoryW(path->c_str()))
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x004C8FC0
bool ECFileAccess::CopyFile(const ECBase::ECString &source, const ECBase::ECString &destination, bool failIfExists)
{
    const wchar_t *destinationPath = destination.c_str();
    const wchar_t *sourcePath = source.c_str();
    int result = CopyFileW(sourcePath, destinationPath, failIfExists);
    if (result > 0)
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x004C9010
bool __cdecl ECFileAccess::CreateDirectory(const ECBase::ECString &pathRef, bool recursive)
{
    ECBase::ECString *s = const_cast<ECBase::ECString *>(&pathRef);
    if (s->operator==(L".\\"))
    {
        return false;
    }
    bool bl = true;
    if (!recursive)
    {
        const wchar_t *p = s->c_str();
        BOOL ok = CreateDirectoryW(p, 0);
        if (ok == 0 && GetLastError() != 0xb7)
        {
            bl = false;
        }
    }
    else
    {
        int idx = s->Find(L"\\", 0);
        if (idx == -1)
        {
            bl = CreateDirectory(pathRef, false);
        }
        else
        {
            if (idx == 0)
            {
                idx = s->Find(L"\\", 2);
            }
            while (idx != -1)
            {
                idx = s->Find(L"\\", idx + 1);
                bl = CreateDirectory(s->CheckedSubstring(0, idx), false);
            }
        }
    }
    return bl;
}

// FUNCTION: 0x004C97C0
bool ECFileAccess::FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                             ECBase::ECList<DirectoryEntry> &files, bool sort)
{
    bool result = false;
    bool done = false;
    ECBase::ECString search(path);
    DirectoryEntry entry;
    if (LastPathCharacter(search) != L'\\')
    {
        search.ECBase::PoolString::append(1, L'\\');
    }
    search.append(pattern);

    WIN32_FIND_DATAW data;
    HANDLE handle = FindFirstFileW(search.c_str(), &data);
    if (handle != INVALID_HANDLE_VALUE)
    {
        BOOL(WINAPI * nextFile)(HANDLE, LPWIN32_FIND_DATAW) = FindNextFileW;
        result = true;
        do
        {
            ECBase::ECString name;
            if (wcscmp(data.cFileName, L".") != 0 && wcscmp(data.cFileName, L"..") != 0)
            {
                entry.isDirectory = (data.dwFileAttributes >> 4) & 1;
                name.Assign(data.cFileName);
                entry.name = name;
                entry.fileSize = data.nFileSizeLow;
                entry.lastWriteTime = (((unsigned __int64)data.ftLastWriteTime.dwHighDateTime << 32) |
                                       data.ftLastWriteTime.dwLowDateTime) -
                                      116444736000000000ULL;
                entry.lastWriteTime /= 10000000;
                files.push_back(entry);
            }
            if (!nextFile(handle, &data))
            {
                if (GetLastError() != ERROR_NO_MORE_FILES)
                {
                    done = true;
                    result = false;
                }
                else
                {
                    done = true;
                }
            }
        } while (!done);
        if (sort)
        {
            files.sort();
        }
        FindClose(handle);
    }
    return result;
}

// FUNCTION: 0x004C9A90
bool ECFileAccess::FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort)
{
    return FindFiles(*path, ECBase::ECString(L"*"), *files, sort);
}

// FUNCTION: 0x004C9B10
bool __cdecl ECFileAccess::DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d)
{
    ECBase::ECString unused;
    bool ok = true;
    ECBase::ECList<DirectoryEntry> list((DirectoryEntry()));
    ECBase::ECList<DirectoryEntry>::Cursor it;
    DirectoryEntry entry;
    ECBase::ECString dir(path);
    if (dir.Right(1) != L"\\")
        dir.append(L"\\");
    FindAllFiles(&dir, &list, 0);
    entry = *list.front(&it);
    while (it.second == true && ok == true)
    {
        if (entry.isDirectory == true)
        {
            if (c || d)
                ok = DeleteTree(dir + entry.name, c, d, c, d);
        }
        else if (a)
        {
            ok = DeleteFile(dir + entry.name);
        }
        entry = *list.GetNext(&it);
    }
    if (b && ok == true)
        ok = RemoveDirectory(&dir);
    return ok;
}

// FUNCTION: 0x004CA620
bool ECFileAccess::Aliases::Add(void *name, void *path)
{
    bool result = false;
    if (static_cast<ECBase::ECString *>(name)->size() > 0)
    {
        AliasNode *cur = head;
        AliasNode *prev = 0;
        bool found = false;
        if (cur != 0)
        {
            do
            {
                if (found)
                {
                    goto done;
                }
                if (cur->entry.first == *static_cast<ECBase::ECString *>(name))
                {
                    found = true;
                }
                else
                {
                    if (cur->entry.first > *static_cast<ECBase::ECString *>(name))
                    {
                        break;
                    }
                    prev = cur;
                    cur = cur->next;
                }
            } while (cur != 0);
            if (found)
            {
                goto done;
            }
        }
        AliasNode *node = new AliasNode;
        node->entry.first = *static_cast<ECBase::ECString *>(name);
        node->entry.second = *static_cast<ECBase::ECString *>(path);
        node->next = cur;
        if (prev != 0)
        {
            prev->next = node;
        }
        else
        {
            head = node;
        }
        result = true;
    }
done:
    return result;
}

// FUNCTION: 0x004C93E0 std::list<ECFileAccess::DirectoryEntry>::push_back

// FUNCTION: 0x004C9550 std::list<ECFileAccess::DirectoryEntry>::sort

// ECList's constructor for the directory-entry list: the head node, the
// fallback entry, the size
// FUNCTION: 0x00408280
template <>
ECBase::ECList<ECFileAccess::DirectoryEntry>::ECList(ECFileAccess::DirectoryEntry fallback) : defaultValue(fallback)
{
}
