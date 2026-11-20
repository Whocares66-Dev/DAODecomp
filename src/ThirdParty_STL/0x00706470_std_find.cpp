#include <algorithm>
class KeyedEntryList { public: struct Entry { int key, unk4, unk8; bool operator==(const Entry& o) const { return key == o.key && unk4 == o.unk4 && unk8 == o.unk8; } }; };
// FUNCTION: 0x00706470 std::_Find<KeyedEntryList::Entry*,KeyedEntryList::Entry>
template KeyedEntryList::Entry* std::_Find<KeyedEntryList::Entry*, KeyedEntryList::Entry>(KeyedEntryList::Entry*, KeyedEntryList::Entry*, const KeyedEntryList::Entry&);
