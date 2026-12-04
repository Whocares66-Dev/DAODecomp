// The original translation unit of the object 0x004CA590..0x004CAA00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECFileAccess/Aliases.h"
#include <memory>

extern ECBase::ECString g_emptyString;

static __forceinline bool ResolveAlias(ECFileAccess::AliasNode *node, const ECBase::ECString &prefix,
                                       ECBase::ECString &result)
{
    for (; node; node = node->next)
    {
        if (node->entry.first == prefix)
        {
            result = node->entry.second;
            return true;
        }
    }
    return false;
}

#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include <wchar.h>
#undef RemoveDirectory
#undef DeleteFile
#undef CopyFile
#include "EngineServices.h"

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::push_back(
    const ECFileAccess::DirectoryEntry &);

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(0)
{
}

extern EngineServices *g_services;

__declspec(noinline) ECFileAccess::Aliases *__fastcall GetServiceAliases(EngineServices *services);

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

#include "SaveGame.h"
#include "Gff4/BlockRef.h"
#include "LocString.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "Eclipse/GroupedInputMappings.h"
#include <windows.h>
#include "C2DASource.h"
#include <string.h>
#include <stdarg.h>
#include <xstring>
#include "CRules.h"
#include "GUI/GUISystem.h"
#include "CClientExoApp.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "GUI/HighlightInfo.h"
#include "ECResMan/ResMan.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "EclipseGame.h"
#include "GUI/DragonAgeGUISystem.h"
#include "LockerUploadRequest.h"
#include "OnlineFeatures.h"
#include "PopupData.h"

// From src/GUI/0x004CA960_Crc32.cpp
// Candidate for 0x004CA960 Crc32.

extern const unsigned int g_crc32Table[256];

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

namespace CharGen
{
extern wchar_t *s_rimNames[2];

extern unsigned s_rimCount;

void ReleaseRims();

} // namespace CharGen

#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include <new>
#include "ScriptVariableNames.h"
#include "ClampedUnitFloat.h"
#include "Rect.h"

// FUNCTION: 0x004CA590
void ECFileAccess::Aliases::Clear()
{
    for (AliasNode *node = head; node != 0; node = head)
    {
        head = node->next;
        std::auto_ptr<ECFileAccess::AliasNode> guard(node);
    }
    head = 0;
}

// FUNCTION: 0x004CA610
ECFileAccess::Aliases::~Aliases()
{
    Clear();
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

// FUNCTION: 0x004CA710
bool ECFileAccess::Aliases::Remove(void *name)
{
    bool result = false;
    const ECBase::ECString &alias = *static_cast<const ECBase::ECString *>(name);
    if (alias.size() > 0)
    {
        AliasNode *prev = 0;
        AliasNode *node = head;
        while (node != 0)
        {
            if (node->entry.first == alias)
            {
                if (prev != 0)
                {
                    prev->next = node->next;
                }
                else
                {
                    head = node->next;
                }
                delete node;
                result = true;
                break;
            }
            prev = node;
            node = node->next;
        }
    }
    return result;
}

// FUNCTION: 0x004CA780
ECBase::ECString ECFileAccess::Aliases::Path(const ECBase::ECString &name)
{
    ECBase::ECString result;
    if (name.size() > 0)
    {
        int colon = name.find(L':', 0);
        if (colon >= 0)
        {
            AliasNode *node = head;
            ECBase::ECString prefix = name.CheckedSubstring(0, colon);
            if (!node || !ResolveAlias(node, prefix, result))
            {
                result = prefix;
                result.append(L":");
            }
            name.CheckedSubstring(colon + 1, name.size()).ToLowerAscii(prefix);
            result.append(prefix);
        }
        else
        {
            result = name;
        }
    }
    return result;
}

// FUNCTION: 0x004CA8D0
const ECBase::ECString &ECFileAccess::Aliases::Find(const ECBase::ECString &name)
{
    if (name.size() > 0)
    {
        for (AliasNode *node = head; node != 0; node = node->next)
        {
            if (node->entry.first == name)
            {
                return node->entry.second;
            }
        }
    }
    return g_emptyString;
}

// From src/Core/ECString.cpp (formerly ECBase::ECString::HasExtensionOfThree)
// FUNCTION: 0x004CA910
int ECFileAccess::Aliases::HasExtensionOfThree(const ECBase::ECString *name)
{
    if (name->GetLength() > 4)
    {
        unsigned idx = name->GetLength() - 4;
        if (name->CharAt(idx) == L'.')
            return 1;
    }
    return 0;
}

// folded in the exe with Stub::ClearDword_0x0 (0x00451780)
ECFileAccess::Aliases::Aliases()
{
    head = 0;
}

// FUNCTION: 0x004CA960
unsigned int Crc32(const unsigned char *data, unsigned int len)
{
    unsigned int crc = 0xffffffff;
    unsigned int i = 0;
    unsigned int n = len;
    if (n > 0)
    {
        do
        {
            unsigned int low = crc & 0xff;
            unsigned int idx = data[i] ^ low;
            crc = (crc >> 8) ^ g_crc32Table[idx];
            i = i + 1;
        } while (i < n);
    }
    return ~crc;
}

// FUNCTION: 0x004CA9A0
unsigned int Crc32Wide(const void *data, int length)
{
    unsigned int crc = 0xFFFFFFFFu;
    unsigned int n = (unsigned int)(length * 2);
    if (n != 0)
    {
        const unsigned char *p = (const unsigned char *)data + 1;
        unsigned int count = ((n - 1) >> 1) + 1;
        do
        {
            crc = (crc >> 8) ^ g_crc32Table[(crc & 0xFF) ^ p[-1]];
            crc = (crc >> 8) ^ g_crc32Table[(crc & 0xFF) ^ p[0]];
            p += 2;
            --count;
        } while (count != 0);
    }
    return ~crc;
}
