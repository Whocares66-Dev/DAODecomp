// Candidate for 0x00894630 Eclipse::GroupedInputMappings::GetAction.

#include <LocString.h>


class AttrStub {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Slot2(void* key);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void* Slot6(std::wstring* key);
};

class Stub {
public:
    void* CallVirtualSlot0(void* p);
};

void* __cdecl __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);

namespace SmartData {
class IAttribute {
public:
    static char typeinfo;
};
}

namespace Eclipse {
class GroupedInputMappings {
public:
    class GroupedInputs {
    public:
        static char typeinfo;
    };
    char pad0[0x58];
    AttrStub attr;
    void AddAction(std::wstring* key, LocString* label, int a, int b);
    GroupedInputs* GetAction(std::wstring key);
};
}

// FUNCTION: 0x00894630
Eclipse::GroupedInputMappings::GroupedInputs* Eclipse::GroupedInputMappings::GetAction(std::wstring key)
{
    if (!attr.Slot2(attr.Slot6(&key))) {
        AddAction(&key, &LocString(L"<<ERROR: Uninitialized Mapping Label>>"), 0, 0);
    }
    void* p = ((Stub*)&attr)->CallVirtualSlot0(attr.Slot6(&key));
    return (GroupedInputs*)__RTDynamicCast(p, 0, &SmartData::IAttribute::typeinfo, &GroupedInputs::typeinfo, 0);
}
