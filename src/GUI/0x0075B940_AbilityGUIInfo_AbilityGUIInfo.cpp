#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "AbilityGUIInfo.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Candidate for 0x0075B940 AbilityGUIInfo::AbilityGUIInfo. Check: python tools/daocheck.py <this file>

// Delay the wide string specialization until the recovered dependencies are read.
// The recovered headers embed distinct versions of their dependencies.
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
// These slots have concrete inherited implementations in this build.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include <string>


unsigned int Crc32Wide(void* data, int length);





class AbilityInstance;
class Ability;






// FUNCTION: 0x0075B940
AbilityGUIInfo::AbilityGUIInfo()
    : attr58((Ability*)0), attr68(0), attr78(0), attr88(0), attr98((AbilityInstance*)0)
{
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* named = this;
    {
        std::wstring name(L"AbilityTemplate");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size());
        named->AddMember(key, &attr58);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Row");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size());
        named->AddMember(key, &attr68);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Column");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size());
        named->AddMember(key, &attr78);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"DisplayState");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size());
        named->AddMember(key, &attr88);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"AbilityInstance");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size());
        named->AddMember(key, &attr98);
        named->SetMemberName(&name, key);
    }
}
