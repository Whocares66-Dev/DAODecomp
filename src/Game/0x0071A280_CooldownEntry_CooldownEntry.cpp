#include <windows.h>

namespace std {
class wstring {
public:
    ~wstring();
    int pad[7];
};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template <class T, class L, class S, class O>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};
}

class CooldownEntry {
public:
    ~CooldownEntry();

    int abilityId;
    std::wstring tag;
    float duration;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> timeLeft;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fractionLeft;
};

// FUNCTION: 0x0071A280
CooldownEntry::~CooldownEntry() {}
