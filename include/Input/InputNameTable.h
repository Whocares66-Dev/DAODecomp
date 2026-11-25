#pragma once
#include "ECBase/ECString.h"
#include "WStringMap.h"
#include "Input.h"

namespace Online {
// Online::TextTable has no header of its own yet: what InputNameTable needs of it. 0x2C bytes; constructed from a name
// (0x00488930, the library's TextTable::TextTable_name).
class TextTable {
public:
    int pad0[11];
    TextTable(ECBase::ECString name);
    ~TextTable();
};
}

// The input names' ids, a WStringMap<void*> of ids by name (constructor 0x00521760).
class Input::InputNameTable : public Online::TextTable {
public:
    InputNameTable();
    ~InputNameTable();
    WStringMap<void*> map;
    static InputNameTable* Get();
    int GetId(const ECBase::ECString& name);
};
