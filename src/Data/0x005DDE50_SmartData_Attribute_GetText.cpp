namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring&);
    char pad[28];
};
}
class LocString { public: std::wstring* GetText(); };
class TlkString {};
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    T* Get();
    std::wstring GetText();
};
}
// FUNCTION: 0x005DDE50
template<> std::wstring SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetText()
{
    std::wstring result;
    result = *reinterpret_cast<LocString*>(Get())->GetText();
    return result;
}
