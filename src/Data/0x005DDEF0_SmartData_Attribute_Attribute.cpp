#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
class TlkString { public: int pad[2]; std::wstring text; };
#include "SmartData/Attribute.h"

// FUNCTION: 0x005DDEF0
template<>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
