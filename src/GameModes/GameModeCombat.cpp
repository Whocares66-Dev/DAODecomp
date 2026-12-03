#include "GameModeCombat.h"
#include "GameModeExplore.h"
#include "GameMode.h"
#include "InputModes.h"
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "SmartData/TokenManager.h"
#include "NoWinClassMacros.h"

Messages::ClassInfo GameModeCombat::s_classInfo = {-1, 0};

static __forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

static __forceinline void ActivateInputMode(const ECBase::ECString &name)
{
    int slot = 0;
    InputModes::Get()->Activate(&slot, name);
}

// Members and token objects removed by name: the name is the caller's
// temporary.
static __forceinline void RemoveNamedMember(SmartData::IAttribute *attr, const ECBase::ECString &name)
{
    attr->RemoveMember(attr->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(((SmartData::IAttribute *)&tm->tokens)->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

template <class O> static __forceinline void RegisterTokenObject(const ECBase::ECString &name, O *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int h = Crc32Wide((void *)name.c_str(), (int)name.size());
    tm->SetObject(h, object);
    ((SmartData::IAttribute *)&tm->tokens)->SetMemberName(const_cast<ECBase::ECString *>(&name), h);
}

// FUNCTION: 0x0076E5B0
void GameModeCombat::Enter()
{
    GameModeExplore::Enter();
    ActivateInputMode("GameModeCombat");
}

// FUNCTION: 0x0076E630
void GameModeCombat::Leave(int arg)
{
    {
        DeactivateInputMode(0, "GameModeCombat");
    }
    GameModeExplore::Leave(arg);
}

// FUNCTION: 0x0076E6C0
void GameModeCombat::Update(float dt)
{
    GameModeExplore::Update(dt);
}

// FUNCTION: 0x0076E6D0
GameModeCombat::~GameModeCombat()
{
    RemoveNamedMember(this, L"InCombatMode");
    ClearToken(L"GameModeCombat");
}

// FUNCTION: 0x0076E7F0
Messages::ClassInfo *GameModeCombat::GetClassInfo()
{
    return StaticClassInfo();
}

#pragma warning(push)
#pragma warning(disable : 4715)
// FUNCTION: 0x0076E830
int GameModeCombat::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        return GameModeExplore::RegisterClass();
    }
} // HACK(0x0076E830): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)

// FUNCTION: 0x0076E8A0
SmartData::SmartObject *GameModeCombat::Clone()
{
    return new GameModeCombat(*this);
}

// FUNCTION: 0x0076E920
GameModeCombat::GameModeCombat(int a, int b) : GameModeExplore(a, (void *)b)
{
    RegisterTokenObject(L"GameModeCombat", this);
    modeNumber = 1;
    disablesSaving = 1;
    enablesSaving = 0;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeCombat::ShouldShowSelectionRings()
{
    return 1;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GameModeCombat::RegisterMessageHandlers()
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GameModeCombat::UpdateLookAtOffset()
{}
