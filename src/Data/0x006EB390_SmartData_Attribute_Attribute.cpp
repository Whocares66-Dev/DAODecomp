#include <string>
#include <new>
template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
struct TlkString { unsigned char unk00; int unk04; std::wstring unk08; unsigned char unk24, unk25, unk26; };
#include "SmartData/Attribute.h"

// FUNCTION: 0x006EB390
template<>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<TlkString>(other.value) {}
