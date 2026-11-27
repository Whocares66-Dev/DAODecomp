#include "GameModeFixed.h"
#include "GameMode.h"
#include "InputModes.h" // verified class header (tools/adopt.py)
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include <xmmintrin.h>
#include "Quaternion.h"               // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observable.h"
#include "Messages/Observer.h"
#include "SmartData/IAttribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                    ECBase::ECHashParams<unsigned int> >,
                  NamedMemberLookup, InternalStorage, ObserverNotification>
    ObjectAttribute;
}

__forceinline void ActivateInputMode(int slotIndex,
                                     const ECBase::ECString &name) {
  int slot = slotIndex;
  static_cast<InputModes *>(InputModes::Get())->Activate(&slot, name);
}

__forceinline void DeactivateInputMode(int slotIndex,
                                       const ECBase::ECString &name) {
  int slot = slotIndex;
  static_cast<InputModes *>(InputModes::Get())->Deactivate(&slot, name);
}

// From src/GameModes/0x0076D190_GameModeFixed_GameModeFixed.cpp
// FUNCTION: 0x0076D190
GameModeFixed::GameModeFixed(int a, int b) : GameMode(a, (void *)b) {
  this->modeNumber = 7;
}

// From src/GameModes/0x0076D1D0_GameModeFixed_GameModeFixed.cpp
// FUNCTION: 0x0076D1D0
GameModeFixed::~GameModeFixed() {}

// From src/GameModes/0x0076D1F0_GameModeFixed_Enter.cpp
// FUNCTION: 0x0076D1F0
void GameModeFixed::Enter() {
  GameMode::Enter();
  ActivateInputMode(0, L"GameModeFixed");
}

// From src/GameModes/0x0076D270_GameModeFixed_Leave.cpp
// FUNCTION: 0x0076D270
void GameModeFixed::Leave(int arg) {
  {
    DeactivateInputMode(0, L"GameModeFixed");
  }
  GameMode::Leave(arg);
}

// From src/GameModes/0x0076D350_GameModeFixed_GetCameraPose.cpp
// FUNCTION: 0x0076D350
void GameModeFixed::GetCameraPose(void *outPosition, void *outOrientation) {
  __declspec(align(16)) float p[4];
  p[0] = 0.0f;
  p[1] = 0.0f;
  p[2] = 6.0f;
  *(__m128 *)outPosition = *(__m128 *)p;
  float *r =
      (float *)Quaternion::FromYawPitchRoll((Quaternion *)p, 0.0f, 30.0f, 0.0f);
  float *o = (float *)outOrientation;
  o[0] = r[0];
  o[1] = r[1];
  o[2] = r[2];
  o[3] = r[3];
}
