// The original translation unit of the object 0x00724630..0x00724720 (tools/tu_map.py), functions in exe order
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

// From src/Messaging/0x00724630_ConfirmPurchaseMessage_Create.cpp
// FUNCTION: 0x00724630
ConfirmPurchaseMessage *ConfirmPurchaseMessage::Create()
{
    return new ConfirmPurchaseMessage();
}

// From src/Messaging/0x00724690_CancelPurchaseMessage_Create.cpp
// FUNCTION: 0x00724690
Messages::Message *CancelPurchaseMessage::Create()
{
    return new CancelPurchaseMessage();
}
