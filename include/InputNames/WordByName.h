#pragma once
#include "ECBase/ECString.h"
#include <stddef.h>

namespace InputNames {
// Layout proven by subobject_witness and member_witness on constructor 0x00882200.
class WordByName {
public:
    WordByName(unsigned int defaultValue);                  // 0x00882200

    int pad00;                                              // +0x00
    int unk04;                                              // +0x04
    int unk08;                                              // +0x08
    ECBase::ECString name;                                  // +0x0C
    int unk28;                                              // +0x28
};
}

typedef char InputNames_WordByName_off_name[offsetof(InputNames::WordByName, name) == 0x0C ? 1 : -1];
typedef char InputNames_WordByName_off_unk28[offsetof(InputNames::WordByName, unk28) == 0x28 ? 1 : -1];
