#pragma once

namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0), y(0), z(0) {}
};
}

#define DAOH_NOUNION
#define DAOH_HAS_Math_Vector4f
#include <GameModeExplore.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();

};
}

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template <class T, class A, class B, class C>
class Attribute {
public:
    int unk0[4];
    Attribute(const int& initial);
    ~Attribute();
};
}

class CursorTarget : public SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    CursorTarget();
    ~CursorTarget();
    int areaRow;  // +0x10 own, 1 files; also: int32_t areaRow (structs.csv, 1 files)
    int shape;  // +0x14 own, 1 files; also: int32_t shape (structs.csv, 1 files)
    float size;  // +0x18 own, 1 files
    float length;  // +0x1C own, 1 files
    Math::Vector4f center;  // +0x20 own, 1 files
    Math::Vector4f direction;  // +0x30 own, 1 files
    int ability;  // +0x40 own, 1 files; also: int32_t ability (structs.csv, 1 files)
    int abilityType;  // +0x44 own, 1 files; also: int32_t abilityType (structs.csv, 1 files)
    unsigned int item;  // +0x48 own, 1 files; also: uint32_t item (structs.csv, 1 files)
    int targetType;  // +0x4C own, 1 files; also: int32_t targetType (structs.csv, 1 files)
    int caster;  // +0x50 own, 1 files; also: ObjectId caster (structs.csv, 1 files)
    char pad_0054[0x14];  // +0x54 unproven
    std::wstring unk68;  // +0x68 own, 2 files
};
