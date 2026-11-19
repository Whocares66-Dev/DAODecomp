namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
struct ECString {
    int pad[7];
};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class O>
class Attribute {
public:
    int pad[(sizeof(T) == 4) ? 4 : 10];
    ~Attribute();
};

class SmartObject {
public:
    ~SmartObject();
    int pad0[2];
};
}

namespace GUI {
class Ingredient : public SmartData::SmartObject {
public:
    char pad1[0x50];
    std::wstring name58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr74;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr9C;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrC4;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrD4;
    std::wstring nameE4;
    ~Ingredient();
};
}

// FUNCTION: 0x00726200
GUI::Ingredient::~Ingredient() {
}
