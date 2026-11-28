#pragma once
#include "ECBase/ECString.h"
#include "Online/TextTable.h"
#include "WStringMap.h"
#include "Input.h"

// The input names' ids, a WStringMap<void*> of ids by name (constructor
// 0x00521760).
class Input::InputNameTable : public Online::TextTable
{
  public:
    InputNameTable();
    ~InputNameTable();
    WStringMap<void *> map;
    static InputNameTable *Get();            // 0x005217D0
    int GetId(const ECBase::ECString &name); // 0x005218B0
    void RegisterInputName(const int &key,
                           const ECBase::ECString &name); // 0x00895EB0
};
