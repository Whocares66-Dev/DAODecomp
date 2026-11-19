namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0), y(0), z(0) {}
};
}

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

#define DAOH_NOUNION
#define DAOH_HAS_Math_Vector4f
#include <GameModeExplore.h>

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
    int areaRow;
    int shape;
    float size;
    float length;
    Math::Vector4f center;
    Math::Vector4f direction;
    int ability;
    int abilityType;
    unsigned int item;
    int targetType;
    int caster;
    int pad54[5];
    std::wstring unk68;
    ~CursorTarget();
};

// FUNCTION: 0x0070C520
CursorTarget::CursorTarget() : SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>(0) {
    ((GameModeExplore*)this)->ResetAbilityTargeting();
}
