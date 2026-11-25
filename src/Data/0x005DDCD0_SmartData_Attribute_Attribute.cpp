#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();

struct TlkString { unsigned char a00; int a04; std::wstring s08; unsigned char b24, b25, b26; };
#include "SmartData/Attribute.h"

// FUNCTION: 0x005DDCD0
template<>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(TlkString const& value) : InternalStorage<TlkString>(value) {}
