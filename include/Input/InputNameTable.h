#pragma once
#include "ECBase/ECString.h"
#include "Online/TextTable.h"
#include "WStringMap.h"
#include "Input.h"

// The input names' ids, a WStringMap<void*> of ids by name (constructor 0x00521760).
class Input::InputNameTable : public Online::TextTable {
public:
    InputNameTable();
    ~InputNameTable();
    WStringMap<void*> map;
    static InputNameTable* Get();
    int GetId(const ECBase::ECString& name);
};
