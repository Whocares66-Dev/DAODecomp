namespace std {
template <class T>
class numpunct {
public:
    short vfunction2();
};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
bool operator==(const L& a, const void* b);
}

// FUNCTION: 0x0069FC20
template <>
bool SmartData::operator==<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>(const SmartData::NoMemberLookup& a, const void* b)
{
    return ((std::numpunct<wchar_t>*)&a)->vfunction2() == ((std::numpunct<wchar_t>*)b)->vfunction2();
}
