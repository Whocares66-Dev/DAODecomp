#include <vector>
#include <algorithm>
class KeyedEntryList { public: struct Entry { int key, unk4, unk8; bool operator==(const Entry& o) const { return key == o.key && unk4 == o.unk4 && unk8 == o.unk8; } }; };
typedef std::vector<KeyedEntryList::Entry>::iterator Iter;
// FUNCTION: 0x00706680 std::remove
template Iter std::remove<Iter, KeyedEntryList::Entry>(Iter, Iter, const KeyedEntryList::Entry&);
