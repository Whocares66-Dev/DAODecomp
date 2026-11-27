#include "SaveGame.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(false) {}

template<> ECFileAccess::DirectoryEntry& std::list<ECFileAccess::DirectoryEntry>::front();
template<> void std::list<ECFileAccess::DirectoryEntry>::clear();

namespace ECFileAccess {
bool __cdecl FindFiles(const ECBase::ECString& path, const ECBase::ECString& pattern, ECBase::ECList<DirectoryEntry>& files, bool sort);
}

// FUNCTION: 0x00645E00
ECBase::ECString __cdecl SaveGame::FindSave(const ECBase::ECString& character, int slot, int kind)
{
    ECBase::ECString result;
    ECBase::ECString folder = SlotFolder(character, slot, kind);
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(folder, L"*.das", files, true);
    ECFileAccess::DirectoryEntry& entry = files.front();
    if (!entry.unk2C && entry.unk28 > 0) {
        result = folder + L"\\" + entry.name;
    }
    return result;
}
