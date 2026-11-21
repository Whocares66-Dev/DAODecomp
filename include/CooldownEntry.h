#pragma once

#include <windows.h>

namespace std {
class wstring {
public:
    ~wstring();
    int pad[7];
__declspec(nothrow) wstring(void* source);
};
}

namespace SmartData {
struct NoMemberLookup {};
}

namespace SmartData {
struct InternalStorage {};
}

namespace SmartData {
struct ObserverNotification {};
}

namespace SmartData {
template <class T, class L, class S, class O>
class Attribute {
public:
    ~Attribute();
    __declspec(nothrow) Attribute(const float& value);
    int pad[4];
};
}


class CooldownEntry {
public:
    ~CooldownEntry();
    CooldownEntry(int id, void* tag, float duration);
    int abilityId;  // +0x0 own, 1 files; also: ? abilityId (own, 2 files), ? ability (used, 1 files)
    std::wstring tag;  // +0x4 own, 3 files; also: std::wstring name (used, 1 files)
    float duration;  // +0x20 own, 4 files; also: int unk20 (used, 1 files)
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> timeLeft;  // +0x24 own, 3 files; also: CooldownTimer timerA (used, 1 files), SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk24 (used, 1 files), SmartData::Attribute<float> timeLeft (structs.csv, 1 files)
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fractionLeft;  // +0x34 own, 3 files; also: CooldownTimer timerB (used, 1 files), SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk34 (used, 1 files), SmartData::Attribute<float> fractionLeft (structs.csv, 1 files)
};


