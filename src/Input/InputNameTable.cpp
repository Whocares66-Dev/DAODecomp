#include "Input/InputNameTable.h"

// These tree members are out of line in the input name table.
template <>
std::map<unsigned int, ECBase::ECString>::iterator
std::map<unsigned int, ECBase::ECString>::find(const unsigned int &);
template <>
ECBase::ECString &
std::map<unsigned int, ECBase::ECString>::operator[](const unsigned int &);
template <>
void *&std::map<ECBase::ECString, void *>::operator[](const ECBase::ECString &);

// FUNCTION: 0x00895EB0
void Input::InputNameTable::RegisterInputName(const int &key,
                                              const ECBase::ECString &name) {
  const unsigned int &id = reinterpret_cast<const unsigned int &>(key);
  (void)(entries.find(id) == entries.end());
  entries[id] = name;
  map.map[name] = reinterpret_cast<void *>(id);
}
