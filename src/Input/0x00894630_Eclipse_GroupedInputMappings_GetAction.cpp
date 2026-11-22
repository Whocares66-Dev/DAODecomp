// Candidate for 0x00894630 Eclipse::GroupedInputMappings::GetAction.

#include "SmartData/IAttribute.h"
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
#define STDWSTRING_H
#include <LocString.h>
#include <typeinfo>

void* __cdecl __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);

namespace Eclipse {
class GroupedInputMappings {
public:
    class GroupedInputs {
    public:
        static char typeinfo;
    };
    char pad0[0x58];
    unsigned int attr;
    void AddAction(std::wstring* key, LocString* label, int a, int b);
    GroupedInputs* GetAction(std::wstring key);
};
}

// FUNCTION: 0x00894630
Eclipse::GroupedInputMappings::GroupedInputs* Eclipse::GroupedInputMappings::GetAction(std::wstring key)
{
    SmartData::IAttribute* attribute = reinterpret_cast<SmartData::IAttribute*>(&attr);
    if (!static_cast<unsigned char>(attribute->HasMember(attribute->GetMemberId(&key)))) {
        AddAction(&key, &LocString(L"<<ERROR: Uninitialized Mapping Label>>"), 0, 0);
    }
    void* p = attribute->SmartData::IAttribute::FindMember(attribute->GetMemberId(&key));
    return (GroupedInputs*)__RTDynamicCast(p, 0, (void*)&typeid(SmartData::IAttribute), &GroupedInputs::typeinfo, 0);
}

