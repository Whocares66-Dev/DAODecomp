#pragma once
// TlkString: the talk-table string an attribute holds (SmartData::Attribute<TlkString>, 0x34 bytes: the attribute's
// 0xC then the string). It is a LocString (sizeof 0x28) with nothing of its own.
#include "LocString.h"
class TlkString : public LocString {
};
typedef char TlkString_size_0x28[sizeof(TlkString) == 0x28 ? 1 : -1];
