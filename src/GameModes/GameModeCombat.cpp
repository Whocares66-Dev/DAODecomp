#include "GameModeCombat.h"
#include "InputModes.h"
#include <GameModeExplore.h>
#include "GameMode.h"
#include "GameModeExplore.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"

#undef GetClassInfo

#undef RegisterClass

class CombatInputName {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    void FUN_004C4140(const char* text);
public:
    explicit CombatInputName(const char* text) { FUN_004C4140(text); }
    ~CombatInputName() { value()->~ECString(); }
    ECBase::ECString* value() { return reinterpret_cast<ECBase::ECString*>(storage); }
};

__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, name);
}

// FUNCTION: 0x0076E5B0
void GameModeCombat::Enter()
{
    GameModeExplore::Enter();
    CombatInputName name("GameModeCombat");
    int slot = 0;
    ((InputModes*)InputModes::Get())->Activate(&slot, *name.value());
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

// FUNCTION: 0x0076E8A0
SmartData::SmartObject* GameModeCombat::Clone()
{
    return (SmartData::SmartObject*)(new GameModeCombat(*this));
}
