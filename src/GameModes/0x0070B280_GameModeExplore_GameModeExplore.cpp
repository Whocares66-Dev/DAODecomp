#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"
#include "GameMode.h"
#include "GameModeExplore.h"
#include "ECBase/ECString.h"
// Candidate for 0x0070B280 GameModeExplore::~GameModeExplore.
// The game exports a distinct, out-of-line wide-string ABI. Do not bind
// that class name to the toolchain's basic_string typedef.
#include "Messages/MessageObserver.h"
// In this binary these two slots have IAttribute default implementations.
// Retain the interface signatures and slot order, but bind their '= 0'
// initializers to class constants instead of marking the functions pure.
#define HasMember(id) HasMember(id); static const bool HasMemberIsPure
#define GetMemberId(name) GetMemberId(name); static const bool GetMemberIdIsPure
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

// These independently verified headers describe alternative views of the
// receiver/observer interfaces. Keep their overlapping helper names distinct.
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"

namespace ECBase {
template<class K> struct ECHashParams;
template<class K, class V, class P> class ECHashMap;
}


typedef ECBase::ECString ExploreName;
struct AttrVtbl {
    void* s0;
    void* s1;
    void* s2;
    void* s3;
    void (__thiscall* RemoveMember)(void* self, unsigned int key);
    void* s5;
    unsigned int (__thiscall* GetMemberId)(void* self, void* name);
};
// Members and token objects removed by name: the name is the caller's temporary.
static __forceinline void RemoveNamedMember(void* attr, const ExploreName& name)
{
    AttrVtbl* v = *(AttrVtbl**)attr;
    v->RemoveMember(attr, v->GetMemberId(attr, (void*)&name));
}
static __forceinline void ClearToken(const ExploreName& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(((SmartData::IAttribute*)&tm->tokens)->GetMemberId((void*)&name));
}

// FUNCTION: 0x0070B280
GameModeExplore::~GameModeExplore()
{
    RemoveNamedMember((char*)this + 0x1c, L"GUITargetedPlayer");
    RemoveNamedMember((char*)this + 0x1c, L"InTargetingMode");
    RemoveNamedMember((char*)this + 0x1c, L"TargetRadius");
    RemoveNamedMember((char*)this + 0x1c, L"CrossHairPosX");
    RemoveNamedMember((char*)this + 0x1c, L"CrossHairPosY");
    RemoveNamedMember((char*)this + 0x1c, L"PendingTargetID");
    ClearToken(L"GameModeExplore");
}
