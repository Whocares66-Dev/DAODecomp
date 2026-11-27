#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"

template<> std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();
template<> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;
__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(0) {}

extern ECBase::ECString g_emptyString;

namespace ECFileAccess {
bool __cdecl FindAllFiles(const ECBase::ECString* path, ECBase::ECList<DirectoryEntry>* files, bool sort);
bool __stdcall FindLanguageEntry(const ECBase::ECString* path, void* unused, ECBase::ECString* wanted,
                                 ECBase::ECDynArray<ECBase::ECString>* fallbacks, ECBase::ECString* out);
}

// FUNCTION: 0x00409EA0
bool __stdcall ECFileAccess::FindLanguageEntry(const ECBase::ECString* path, void* unused,
    ECBase::ECString* wanted, ECBase::ECDynArray<ECBase::ECString>* fallbacks, ECBase::ECString* out)
{
    ECBase::ECList<DirectoryEntry> files((DirectoryEntry()));
    if (FindAllFiles(path, &files, false)) {
        ECBase::ECList<DirectoryEntry>::Cursor it;
        DirectoryEntry current;
        current = *files.front(&it);
        while (it.second) {
            if (current.name.EqualsNoCase(wanted)) {
                *out = current.name;
                return true;
            }
            current = *files.GetNext(&it);
        }

        for (unsigned i = 0; i < fallbacks->size(); ++i) {
            current = *files.front(&it);
            while (it.second) {
                if (current.name.EqualsNoCase(&(*fallbacks)[i])) {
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
