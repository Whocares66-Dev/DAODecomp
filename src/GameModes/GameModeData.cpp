#include "PCH/GamePCH.h"
#include "CClientExoApp.h"
#include "GameModeData.h"
#include "SmartData/SmartObject.h"

#undef GameModeData

// FUNCTION: 0x005D4A50
Messages::ClassInfo *CClientExoApp::StaticClassInfo(){DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

// Emit the shared virtual destructor and vftable for verification.
// FUNCTION: 0x005D4AB0 GameModeData::~GameModeData
GameModeData *CreateGameModeDataForVtable()
{
    return new GameModeData;
}
