#pragma once
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"

namespace Online {
// The engine's string-keyed hash map: Crc32Wide hashing (its lower_bound 0x00A28B50), operator[] out of line
// (0x004889D0, called by XMLParser2::XMLBuilderBase::StartElement 0x008525E0 on an XMLAttributes).
typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > StringMap;

// Named name/value pairs (HTTP parameters or headers, and the XML parser's attributes). Size 0x60: the constructor
// 0x00489200 builds the hash_map at +0, default-constructs a string at +0x28 and copies its string argument into +0x44
// (pool string copy constructor).
class NameValueMap {
public:
    NameValueMap(ECBase::ECString name);  // 0x00489200; the string is passed by value

    StringMap values;                     // +0x00 (0x28 bytes; its element list at +0x04)
    char unk28[0x1C];                     // +0x28 string (type not settled)
    ECBase::ECString name;                // +0x44
};
}
template<> ECBase::ECString& Online::StringMap::operator[](const ECBase::ECString& key);
