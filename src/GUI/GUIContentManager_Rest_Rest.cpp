#include "GUI/GUIContentManager.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "ECBase/ECString.h"
#include "SmartData/TokenManager.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"
#include "AddInsManager.h"
#include "PopupData.h"
#include "Stub.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "AddInDetailsMessage.h"
#include "AddInDisableMessage.h"
#include "AddInEnableMessage.h"
#include "AddInStatusMessage.h"
#include "GoToRedeemCodeMessage.h"
#include "GUIPRCDialogResultMessage.h"
#include "LocString.h"
#include "ECBase/ECDynArray.h"

Messages::ClassInfo GUI::GUIContentManager::s_classInfo = {-1, 0};

namespace Messages
{
bool Send(void *message, void *receiver);
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

bool __stdcall OpenWebPage(ECBase::ECString url);

// FUNCTION: 0x004A9570
bool GUI::GUIContentManager::OpenRedeemCodePage()
{
    ECBase::ECString url(*LocString(0x5b996).GetText());
    ECBase::ECString token(L"");
    if (EclipseGame::Get())
    {
        token = EclipseGame::Get()->GetOnlineFeatures()->GetOnlineToken();
    }
    if (token.size() != 0)
    {
        url.append(ECBase::ECString(L"?token=") + token);
    }
    typedef void(__fastcall * OpenWebPageFastFn)(OnlineFeatures *, ECBase::ECString);
    reinterpret_cast<OpenWebPageFastFn>(&OpenWebPage)(EclipseGame::Get()->GetOnlineFeatures(), url);
    return true;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class PRCInstalledContent;
typedef ECBase::ECDynArray<PRCInstalledContent *> ContentArray;
static __forceinline PRCInstalledContent *&ContentAt(ContentArray *a, unsigned n)
{
    if (!(n < a->InlineSize()))
        _invalid_parameter_noinfo();
    PRCInstalledContent **slot = &a->RawFirstRef()[n];
    _ReadWriteBarrier();
    return *slot;
}
static __forceinline PRCInstalledContent *&ContentIndex(ContentArray *a, unsigned n)
{
    if (!(n < a->InlineSize()))
        _invalid_parameter_noinfo();
    if (n < a->InlineSize())
        return ContentAt(a, n);
    return ContentArray::s_default;
}

// FUNCTION: 0x004AAA40
unsigned GUI::GUIContentManager::ContentIdAt(unsigned index)
{
    unsigned result = 0;
    ContentArray *a = (ContentArray *)((Stub *)((char *)this + 0x88))->GetAddress_0xC();
    if (index < a->InlineSize())
    {
        if (index < a->InlineSize())
            result = (unsigned)ContentIndex(a, index);
        else
            result = (unsigned)ContentArray::s_default;
    }
    return result;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDetailsMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723B20;

template <> inline Handler_0x00723B20::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInDetailsMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInDetailsMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInEnableMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723BA0;

template <> inline Handler_0x00723BA0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInEnableMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInEnableMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDisableMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723C20;

template <> inline Handler_0x00723C20::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInDisableMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInDisableMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInStatusMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723CA0;

template <> inline Handler_0x00723CA0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::AddInStatusMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInStatusMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GoToRedeemCodeMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723D20;

template <> inline Handler_0x00723D20::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::GoToRedeemCodeMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GUIPRCDialogResultMessage,
                                                        &GUI::GUIContentManager::HandleMessage>
    Handler_0x00723DA0;

template <> inline Handler_0x00723DA0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::GUIPRCDialogResultMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_GUIPRCDialogResultMessage;
}

#pragma warning(disable : 4716)
