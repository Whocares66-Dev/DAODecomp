#include "PCH/GamePCH.h"
#include "GameModeCombat.h"
#include "MapWithDescriptor.h"
#include "GameModeExplore.h"
#include "InputModes.h"
#include "ECBase/ECString.h"
#include "SmartData/TokenManager.h"
#include "NoWinClassMacros.h"

Messages::ClassInfo GameModeCombat::s_classInfo = {-1, 0};

static __forceinline void ActivateInputMode(const ECBase::ECString &name)
{
    int slot = 0;
    InputModes::Get()->Activate(&slot, name);
}

static __forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    SmartData::IAttribute *tokens = &manager->tokens;
    manager->ClearObject(tokens->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void RemoveNamedMember(SmartData::IAttribute *attr, const ECBase::ECString &name)
{
    attr->RemoveMember(attr->GetMemberId(const_cast<ECBase::ECString *>(&name)));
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

// FUNCTION: 0x0076E830
void GameModeCombat::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        GameModeExplore::RegisterClass();
    }
}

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
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GameModeCombat::UpdateLookAtOffset()
{
}

// FUNCTION: 0x00AD2C70 `dynamic initializer for 'DAT_00c378c0''
// FUNCTION: 0x00AD7E00 `dynamic atexit destructor for 'DAT_00c378c0''
MapWithDescriptor DAT_00c378c0((LocString()));
// FUNCTION: 0x00AD2CA0 `dynamic initializer for 'DAT_00c378f8''
// FUNCTION: 0x00AD7E10 `dynamic atexit destructor for 'DAT_00c378f8''
MapWithDescriptor DAT_00c378f8((LocString()));
// FUNCTION: 0x00AD2CD0 `dynamic initializer for 'DAT_00c37930''
// FUNCTION: 0x00AD7E20 `dynamic atexit destructor for 'DAT_00c37930''
MapWithDescriptor DAT_00c37930((LocString()));
// FUNCTION: 0x00AD2D00 `dynamic initializer for 'DAT_00c37968''
// FUNCTION: 0x00AD7E30 `dynamic atexit destructor for 'DAT_00c37968''
MapWithDescriptor DAT_00c37968((LocString()));
