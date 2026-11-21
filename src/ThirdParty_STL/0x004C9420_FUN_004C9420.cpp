#include <list>
class ECFileAccess {
public:
    class DirectoryEntry {
    public:
        bool operator<(const DirectoryEntry&) const;
        bool operator==(const DirectoryEntry&) const;
    };
};
// Merges sorted directory entries from another list.
// FUNCTION: 0x004C9420 std::list<ECFileAccess::DirectoryEntry>::merge
template class std::list<ECFileAccess::DirectoryEntry>;

