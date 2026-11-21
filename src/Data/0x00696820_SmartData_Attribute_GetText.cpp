namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
    int unk0;
    wchar_t buffer[8];
    unsigned int size;
    unsigned int capacity;
};
}
namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute {
public:
    std::wstring* Get();
    std::wstring GetText();
    
};
}

// FUNCTION: 0x00696820
template<> std::wstring SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::GetText()
{
    std::wstring result;
    result = *Get();
    return result;
}
