namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

struct Guard {
    Guard() {}
    ~Guard();
};

class LocString {
public:
    LocString();
    int pad0[2];
    std::wstring text;
    int pad1;
};

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class TlkString;
template<class A, class B, class C, class D> class Attribute {
public:
    Attribute(const LocString& tlkString);
    Attribute(const Attribute& other);
    int pad[13];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    void resize(unsigned int count);
    int pad0;
    T* first;
    T* last;
    T* end;
    Guard guard;
};
}

typedef SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x006F1660
ECBase::ECDynArray<AttrT>::ECDynArray(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) {
        resize(count);
    }
}
