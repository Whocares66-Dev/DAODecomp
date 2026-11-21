#include "../../include/type_info.h"

type_info::~type_info() {
    _Type_info_dtor(this);
}

// From src/ThirdParty_CRT/0x008E0DCB_FUN_008E0DCB.cpp
// FUNCTION: 0x008E0DCB type_info::~type_info
