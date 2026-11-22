#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw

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

#pragma inline_depth(0)
// FUNCTION: 0x00726200
GUI::Ingredient::~Ingredient() {
}
