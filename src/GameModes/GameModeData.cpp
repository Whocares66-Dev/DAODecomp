// The original translation unit of the object 0x005D4A50..0x005D4AC0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CClientExoApp.h"
#include "GameModeData.h"

// FUNCTION: 0x005D4A50
Messages::ClassInfo *CClientExoApp::StaticClassInfo(){DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

// Emit the shared virtual destructor and vftable for verification.
// FUNCTION: 0x005D4AB0 GameModeData::~GameModeData
GameModeData *CreateGameModeDataForVtable()
{
    return new GameModeData;
}
