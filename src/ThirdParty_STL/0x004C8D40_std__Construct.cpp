#include <memory>
#include "ECFileAccess/DirectoryEntry.h"

// The verified string declaration omits the out-of-line copy constructor.
struct WideStringCopy {
    void FUN_004c2510(const std::wstring&);
};

struct DirectoryEntryCopy {
    DirectoryEntryCopy(const ECFileAccess::DirectoryEntry& other) {
        ECFileAccess::DirectoryEntry* entry = reinterpret_cast<ECFileAccess::DirectoryEntry*>(this);
        reinterpret_cast<WideStringCopy*>(&entry->name)->FUN_004c2510(other.name);
        entry->unk20low = other.unk20low;
        entry->unk24 = other.unk24;
        entry->unk28 = other.unk28;
        entry->unk2C = other.unk2C;
    }
};

// FUNCTION: 0x004C8D40 std::_Construct<ECFileAccess::DirectoryEntry,ECFileAccess::DirectoryEntry>
template<> void std::_Construct<ECFileAccess::DirectoryEntry, ECFileAccess::DirectoryEntry>(ECFileAccess::DirectoryEntry* entry, const ECFileAccess::DirectoryEntry& other) {
    void* storage = entry;
    ::new (storage) DirectoryEntryCopy(other);
}

