#pragma once

namespace SmartData {
struct NoMemberLookup;
}

namespace SmartData {
struct InternalStorage;
}

namespace SmartData {
struct ObserverNotification;
}

namespace SmartData {
template<class T, class A, class B, class C>
class Attribute {
public:
    Attribute(const T& value);
    ~Attribute();
    char pad[0x10];
};
}

class SubActionProgress {
public:
    SubActionProgress();
    int subActionType;  // +0x0 own, 1 files
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> progress;  // +0x4 own, 1 files; also: float progress (used, 1 files), SmartData::Attribute<float> progress (structs.csv, 1 files)
    unsigned char interrupted;  // +0x14 own, 2 files; also: uint8_t interrupted (structs.csv, 1 files)
    char pad_0015[0x3];  // +0x15 to the end, unproven
};
