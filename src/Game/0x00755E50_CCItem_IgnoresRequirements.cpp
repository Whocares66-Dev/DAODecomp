#include <new>

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class A, class B, class C>
class Attribute {
public:
    Attribute(const T& value) throw();
    ~Attribute() throw();
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    bool Contains(void* item);
};
}

class CRules {
public:
    static float __cdecl GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue);
};

class Stub {
public:
    void* GetAddress_0xC();
};

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

struct RawAttr {
    int w[4];
};

class CCItem {
public:
    int pad0[0x680 / 4];
    Stub properties;
    bool IgnoresRequirements();
};

// FUNCTION: 0x00755E50
bool CCItem::IgnoresRequirements()
{
    RawAttr raw;
    int v = (int)CRules::GetGlobalFloat(0x12, 0x3fc13de1, 0.0f);
    new (&raw) IntAttr(v);
    IntAttr* attr = (IntAttr*)&raw;
    bool r = ((ECBase::ECDynArray<int>*)properties.GetAddress_0xC())->Contains(attr);
    attr->~IntAttr();
    return r;
}
