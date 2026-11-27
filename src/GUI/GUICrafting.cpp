#include "GUI/GUICrafting.h"
#include "CountIngredientsMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "Messages/MessageReceiver.h"
#include <vector>
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICrafting, CountIngredientsMessage,
    &GUI::GUICrafting::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICrafting::*Callback)(const ::CountIngredientsMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICrafting::HandleMessage_CountIngredientsMessage;
}

namespace ECBase {
template<class T> class ECDynArray;
}


#define HasMember(param) HasMember(param); static const bool HasMemberIsPure

#define GetMemberId(param) GetMemberId(param); static const bool GetMemberIdIsPure

#undef GetMemberId

#undef HasMember

namespace ECBase {
struct unk_ptr;
}


namespace ECBase {
template<class T> struct ECHashParams;
}


namespace ECBase {
template<class K, class V, class P> struct ECHashMap;
}


namespace GUI {
struct Recipe;
}


// FUNCTION: 0x00726560
void GUI::GUICrafting::RegisterHandler_CountIngredientsMessage()
{
    Handler* h = new Handler;
    if ((CountIngredientsMessage::GetType::s_guard & 1) == 0) {
        CountIngredientsMessage::GetType::s_guard |= 1;
        CountIngredientsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&CountIngredientsMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00726660
void GUI::GUICrafting::RegisterMessageHandlers()
{
    GUI::GUICrafting* self = (GUI::GUICrafting*)MessageRegistry::Get();
    self->RegisterHandler_CountIngredientsMessage();
    self = (GUI::GUICrafting*)MessageRegistry::Get();
    self->RegisterHandler_CraftItemMessage();
}

// FUNCTION: 0x00727470
GUI::GUICrafting::~GUICrafting() {
 ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&field_0xD0)->GetAddress_0xC())->DestroyAll(0);
}
