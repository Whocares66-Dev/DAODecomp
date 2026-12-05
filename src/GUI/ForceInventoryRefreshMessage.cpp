// The original translation unit of the object 0x00606EC0..0x00607020 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/ForceInventoryRefreshMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::ForceInventoryRefreshMessage::s_classInfo = {-1, 0};

unsigned int GUI::ForceInventoryRefreshMessage::GetType::s_guard;

namespace Messages
{
extern int s_classInfo[1];

}

#include "Graphics/IRenderableNode.h"
#include "Graphics/IBaseObject.h"
#include "CClientExoApp.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h"
#include <windows.h>
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "AnimBaseWield.h"
#include "EffectGUIInfo.h"
#include "Ability.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "SubActions.h"
#include "CAppearance.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "TintBlock.h"
#include <xmmintrin.h>
#include <math.h>

class CCParty;

#include "GUI/ShowInventoryGUIMessage.h"
#include "Messages/DataStream.h"

// From src/GUI/0x00606EC0_GUI_ForceInventoryRefreshMessage_GetType.cpp
// FUNCTION: 0x00606EC0
inline __declspec(noinline) void *GUI::ForceInventoryRefreshMessage::GetType()
{
    if ((GUI::ForceInventoryRefreshMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ForceInventoryRefreshMessage::GetType::s_guard = GUI::ForceInventoryRefreshMessage::GetType::s_guard | 1;
        GUI::ForceInventoryRefreshMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ForceInventoryRefreshMessage::s_classInfo;
}

void *ForceEmitForceInventoryRefreshGetType(GUI::ForceInventoryRefreshMessage *m)
{
    return m->ForceInventoryRefreshMessage::GetType();
}

// From src/GUI/0x00606EF0_GUI_ForceInventoryRefreshMessage_InitType.cpp
// FUNCTION: 0x00606EF0
void GUI::ForceInventoryRefreshMessage::InitType()
{
    if ((GUI::ForceInventoryRefreshMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ForceInventoryRefreshMessage::GetType::s_guard = GUI::ForceInventoryRefreshMessage::GetType::s_guard | 1;
        GUI::ForceInventoryRefreshMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUI::ForceInventoryRefreshMessage::Read(void *)
{
}

// From src/Game/0x00606F10_ControlledCreatureId.cpp
// FUNCTION: 0x00606F10
int __fastcall ControlledCreatureId(CCParty *)
{
    if (g_clientExoApp == 0)
        return -1;
    return g_clientExoApp->GetControlledCreatureId();
}

// From src/GUI/0x00606FA0_GUI_ShowInventoryGUIMessage_Create.cpp
// FUNCTION: 0x00606FA0
void *GUI::ShowInventoryGUIMessage::Create()
{
    GUI::ShowInventoryGUIMessage *p = new GUI::ShowInventoryGUIMessage();
    return p;
}
