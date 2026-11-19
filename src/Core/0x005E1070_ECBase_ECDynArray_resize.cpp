namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace ECBase {
class ECString;
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const std::wstring& value);
    Attribute(const Attribute& other) { pad[0] = other.pad[0]; }
    int pad[10];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void resize(unsigned int n);
    void FUN_005E0920(unsigned int n, SmartData::Attribute<ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> value);
    T* first;
    T* last;
};
}

// FUNCTION: 0x005E1070
void ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::resize(unsigned int n)
{
    FUN_005E0920(n, SmartData::Attribute<ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>(std::wstring()));
}
