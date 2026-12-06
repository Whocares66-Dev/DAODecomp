#include "PCH/GamePCH.h"
#include "GameModeFixed.h"
#include "CClientExoApp.h"
#include "MapWithDescriptor.h"
#include "GameMode.h"
#include "InputModes.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include <xmmintrin.h>
#include "Quaternion.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "Messages/Observable.h"
#include "Messages/Observer.h"
#include "SmartData/IAttribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"

namespace SmartData
{
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                  InternalStorage, ObserverNotification>
    ObjectAttribute;
}

__forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    static_cast<InputModes *>(InputModes::Get())->Activate(&slot, name);
}

__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    static_cast<InputModes *>(InputModes::Get())->Deactivate(&slot, name);
}

// From src/GameModes/0x0076D190_GameModeFixed_GameModeFixed.cpp
// FUNCTION: 0x0076D190
GameModeFixed::GameModeFixed(int a, int b) : GameMode(a, (void *)b)
{
    this->modeNumber = 7;
}

// From src/GameModes/0x0076D1D0_GameModeFixed_GameModeFixed.cpp
// FUNCTION: 0x0076D1D0
GameModeFixed::~GameModeFixed()
{
}

// From src/GameModes/0x0076D1F0_GameModeFixed_Enter.cpp
// FUNCTION: 0x0076D1F0
void GameModeFixed::Enter()
{
    GameMode::Enter();
    ActivateInputMode(0, L"GameModeFixed");
}

// From src/GameModes/0x0076D270_GameModeFixed_Leave.cpp
// FUNCTION: 0x0076D270
void GameModeFixed::Leave(int arg)
{
    {
        DeactivateInputMode(0, L"GameModeFixed");
    }
    GameMode::Leave(arg);
}

// From src/GameModes/0x0076D350_GameModeFixed_GetCameraPose.cpp
// FUNCTION: 0x0076D350
void GameModeFixed::GetCameraPose(void *outPosition, void *outOrientation)
{
    {
        __declspec(align(16)) float p[4];
        p[0] = 0.0f;
        p[1] = 0.0f;
        p[2] = 6.0f;
        *(__m128 *)outPosition = *(__m128 *)p;
    }
    *static_cast<Quaternion *>(outOrientation) = Quaternion::FromYawPitchRoll(0.0f, 30.0f, 0.0f);
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeFixed::IsBaseMode()
{
    return 1;
}

// FUNCTION: 0x00AD2A30 `dynamic initializer for 'DAT_00c375e0''
// FUNCTION: 0x00AD7D40 `dynamic atexit destructor for 'DAT_00c375e0''
MapWithDescriptor DAT_00c375e0((LocString()));
// FUNCTION: 0x00AD2A60 `dynamic initializer for 'DAT_00c37618''
// FUNCTION: 0x00AD7D50 `dynamic atexit destructor for 'DAT_00c37618''
MapWithDescriptor DAT_00c37618((LocString()));
// FUNCTION: 0x00AD2A90 `dynamic initializer for 'DAT_00c37650''
// FUNCTION: 0x00AD7D60 `dynamic atexit destructor for 'DAT_00c37650''
MapWithDescriptor DAT_00c37650((LocString()));
// FUNCTION: 0x00AD2AC0 `dynamic initializer for 'DAT_00c37688''
// FUNCTION: 0x00AD7D70 `dynamic atexit destructor for 'DAT_00c37688''
MapWithDescriptor DAT_00c37688((LocString()));
