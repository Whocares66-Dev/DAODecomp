#pragma once
#include <hash_map>
#include "ECBase/ECString.h"

namespace Online {
// Named name/value pairs (HTTP parameters or headers). Size 0x60: the constructor 0x00489200 builds the hash_map at +0,
// default-constructs a string at +0x28 and copies its string argument into +0x44 (pool string copy constructor).
class NameValueMap {
public:
    stdext::hash_map<ECBase::ECString, ECBase::ECString> values;  // +0x00 (0x28 bytes; its element list at +0x04)
    char unk28[0x1C];                                             // +0x28 string (type not settled)
    ECBase::ECString name;                                        // +0x44
};
}
