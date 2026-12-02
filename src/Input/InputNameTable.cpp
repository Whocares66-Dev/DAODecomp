#include "Input/InputNameTable.h"

// These tree members are out of line in the input name table.
template <>
std::map<int, ECBase::ECString>::iterator std::map<int, ECBase::ECString>::find(const int &);
template <> ECBase::ECString &std::map<int, ECBase::ECString>::operator[](const int &);
template <> void *&std::map<ECBase::ECString, void *>::operator[](const ECBase::ECString &);

// FUNCTION: 0x00895EB0
void Input::InputNameTable::RegisterInputName(const int &key, const ECBase::ECString &name)
{
    (void)(entries.find(key) == entries.end());
    entries[key] = name;
    map.map[name] = reinterpret_cast<void *>(key);
}
