// The original translation unit of the object 0x00724720..0x00724850 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUIPurchaseConfirm.h"
#include "CClientExoApp.h"
#include "CancelPurchaseMessage.h"
#include "ConfirmPurchaseMessage.h"
#include "ContentManager.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "OfferManager.h"
#include "OnlineFeatures.h"
#include "SmartData/TokenManager.h"
#include <string.h>

inline Messages::Private::MessageHandler::MessageHandler()
{
}

#include "GUI/GUIFloatyLayer.h"
#include "CCArea.h"
#include "CCObject.h"
#include "ECBase/ECDynArray.h"
#include "dao_vc8_intrin.h"
#include <vector>
#include "FloatyLayer.h"

#include "GUI/GUITooltips.h"

template <> __declspec(noalias) SmartData::Attribute<float>::Attribute(const float &) throw();

// From src/Messaging/0x00724720_ConfirmPurchaseMessage_GetType.cpp
// FUNCTION: 0x00724720
void *ConfirmPurchaseMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00724750_ConfirmPurchaseMessage_Clone.cpp
// FUNCTION: 0x00724750
void *ConfirmPurchaseMessage::Clone()
{
    return new ConfirmPurchaseMessage(*this);
}

// From src/Messaging/0x007247C0_ConfirmPurchaseMessage_InitType.cpp
// FUNCTION: 0x007247C0
void ConfirmPurchaseMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007247E0_ConfirmPurchaseMessage_GetName.cpp
// FUNCTION: 0x007247E0
void *ConfirmPurchaseMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"ConfirmPurchaseMessage");
    return &s_name;
}
