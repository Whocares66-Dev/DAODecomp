#include "Input/InputNameTable.h"

// FUNCTION: 0x00895EB0
void Input::InputNameTable::RegisterInputName(const int &key, const ECBase::ECString &name)
{
    (void)(entries.find(key) == entries.end());
    entries[key] = name;
    map.map[name] = reinterpret_cast<void *>(key);
}
