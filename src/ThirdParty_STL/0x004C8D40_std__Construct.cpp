#include <memory>
#include <StdWString.h>
namespace ECFileAccess {
struct EntryName {
    std::wstring value;
    unsigned int pad1C;
    EntryName(const EntryName& other) : value(other.value) {}
};
struct DirectoryEntry {
    EntryName name;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned char unk2C;
};
}
// FUNCTION: 0x004C8D40 std::_Construct<ECFileAccess::DirectoryEntry,ECFileAccess::DirectoryEntry>
template void std::_Construct<ECFileAccess::DirectoryEntry, ECFileAccess::DirectoryEntry>(ECFileAccess::DirectoryEntry*, const ECFileAccess::DirectoryEntry&);
