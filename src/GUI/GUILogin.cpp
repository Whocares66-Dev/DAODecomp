// The original translation unit of the object 0x0061AC20..0x0061FBA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x0061AC20..0x0061FBA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUILogin.h"
#include "GUI/DialogBoxClosedMessage.h" // verified class header (tools/adopt.py)
#include "CClientExoApp.h"
#include "GUTF8Util.h"
#include "MessageRegistry.h"
#include "DoLoginMessage.h"
#include "Messages/Message.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/MessageObserver.h"
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "LocString.h"
#include "DoLogoutMessage.h"
#include "DoCancelLoginMessage.h"
#include "ErrorResultMessage.h"
#include "BeginAccountCreationFlowMessage.h"
#include "UpdateCountrySelectionMessage.h"
#include "UpdateLanguageSelectionMessage.h"
#include "AcceptTOSMessage.h"
#include "HandleOptionChangesMessage.h"
#include "SetForwardingIdMessage.h"
#include "DoCreateAccountMessage.h"
#include "CancelAccountCreationMessage.h"
#include "ViewTOSMessage.h"
#include "CancelTOSMessage.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CClientOptions.h"
#include "ContentManager.h"
#include "IGUISystem.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Stub.h"
#include "GUIISOEntry.h"
#include "BuyDownloadMessage.h"
#include "PopupData.h"
#include "CCParty.h"
#include "GameModeController.h"
#include "Notifications.h"
#undef GetClassInfo
#undef RegisterClass

template __declspec(noinline) void std::basic_string<wchar_t, std::char_traits<wchar_t>,
                                                     ECMemory::StringAllocator<wchar_t> >::resize(size_type count);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLoginMessage, &GUI::GUILogin::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoLoginMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoLoginMessage);
}

extern CClientOptions *g_ClientOptions;

#include "AddInStatusMessage.h"
#include "AddInsManager.h"
#include "GUI/GUIContentManager.h"

extern CClientExoApp *g_clientExoApp;

#include "FilteredGroupedItemView.h"
#include "GUI/GUISystem.h"
#include "GUI/GUIManager.h"
#include "Eclipse/IGraphicsInternal.h"

extern Eclipse::IGraphicsInternal *g_graphics;

#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"

// VC8 can see the integer attribute constructor here and still calls it out of line.
template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &initialValue) throw()
    : InternalStorage<int>(initialValue)
{
}

// FUNCTION: 0x0061AC20
void GUI::GUILogin::Close()
{
    GUIScene::Close();
    if (!s2e0.GetValueAddress()->empty())
    {
        if (EclipseGame::Get() != 0)
        {
            EclipseGame *game = EclipseGame::Get();
            const OnlineFeatures *features = game->GetOnlineFeatures();
            if (features->storeAvailable != 0)
            {
                game = EclipseGame::Get();
                features = game->GetOnlineFeatures();
                PRCGUIShared *target = features->contentManager2;
                if (target != 0)
                {
                    BuyDownloadMessage message;
                    message.name = *s2e0.GetValueAddress();
                    Messages::Send(&message, target);
                }
            }
        }
        if (!flag308)
        {
            s2e0.Set(L"");
        }
    }
}

// FUNCTION: 0x0061AD40
bool GUI::GUILogin::HandleMessage_DoLoginMessage(void *message)
{
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0)
    {
        char tag[16];
        g_clientExoApp->guiSystem->ShowScene(0x31);
        tag[0] = 0;
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        ECBase::ECString tmp(*s110.GetValueAddress());
        features->strA = tmp;
        features->accountName.Set(features->strA);
        tmp = *s138.GetValueAddress();
        features->str6BB0 = tmp;
        features->Login();
    }
    return true;
}

// FUNCTION: 0x0061AE50
bool GUI::GUILogin::HandleMessage_DoLogoutMessage(void *message)
{
    EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
    s138.Set(L"");
    s160.Set(L"");
    sE8.Set(*LocString(0x5c60f).GetText());
    if (EclipseGame::Get() != 0)
    {
        ((Stub *)EclipseGame::Get()->GetOnlineFeatures())->NoOp();
        ContentManager *cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        if (cm != 0)
        {
            cm->MarkStatusDirty();
            cm->Refresh(0, 1);
        }
        EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
        EclipseGame::Get()->GetOnlineFeatures()->addInChangesPending = 1;
    }
    return true;
}

// FUNCTION: 0x0061AFD0
bool GUI::GUILogin::HandleMessage_HandleOptionChangesMessage(void *message)
{
    if (g_ClientOptions->attr250.Get())
    {
        if (EclipseGame::Get()->GetOnlineFeatures()->isConnected == 0)
        {
            EclipseGame::Get()->GetOnlineFeatures()->BeginConnect();
        }
    }
    if (!g_ClientOptions->attr250.Get())
    {
        if (EclipseGame::Get()->GetOnlineFeatures()->isConnected != 0)
        {
            EclipseGame::Get()->GetOnlineFeatures()->Disconnect();
        }
    }
    return true;
}

// From src/GUI/0x0061B050_GUI_GUILogin_HandleMessage_DoCancelLoginMessage.cpp
// FUNCTION: 0x0061B050
bool GUI::GUILogin::HandleMessage_DoCancelLoginMessage(void *message)
{
    if (!flag308)
    {
        EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
    }
    else
    {
        EclipseGame::Get()->GetOnlineFeatures()->CancelLogin();
        flag309 = false;
    }
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            gs->CloseScene(0x31);
        }
    }
    OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
    if (f->prcRebootFlag != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
    }
    return true;
}

// FUNCTION: 0x0061B0E0
bool GUI::GUILogin::HandleMessage_ErrorResultMessage(const ::ErrorResultMessage &messageRef)
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            DialogBoxClosedMessage msg;
            Messages::Send(&msg, gui);
        }
    }
    return true;
}

// FUNCTION: 0x0061B170
bool GUI::GUILogin::HandleMessage_AcceptTOSMessage(void *message)
{
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        b258.Set(true);
        b268.Set(true);
        gui->HideAndUnstack(0x35);
        if (!flag308)
        {
            EclipseGame::Get()->GetOnlineFeatures()->AcceptTermsOfService(true);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0061B1F0
GUIISOEntry::~GUIISOEntry()
{
}

// FUNCTION: 0x0061B2B0
void GUI::GUILogin::OnShow()
{
    ECBase::ECString name;
    if (EclipseGame::Get() != 0)
    {
        if (sE8.GetValueAddress()->empty() || EclipseGame::Get()->GetOnlineFeatures()->isLoggedIn == 0)
        {
            sE8.Set(*LocString(0x5c60f).GetText());
        }
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (!features->strA.empty())
        {
            name = EclipseGame::Get()->GetOnlineFeatures()->strA;
            if (EclipseGame::Get()->GetOnlineFeatures()->isLoggedIn != 0)
            {
                s138.Set(L"********");
            }
            else
            {
                s138.Set(L"");
                s160.Set(L"");
                EclipseGame::Get()->GetOnlineFeatures()->ClearSavedLogin();
            }
        }
        else
        {
            name = EclipseGame::Get()->GetOnlineFeatures()->strA;
        }
        b210.Set(true);
    }
    s110.Set(name);
    GUI::GUIScene::OnShow();
}

// FUNCTION: 0x0061B4E0
bool GUI::GUILogin::HandleMessage_UpdateCountrySelectionMessage(void *message)
{
    int index = static_cast< ::UpdateCountrySelectionMessage *>(message)->countryIndex;
    if (i1e0.Get() != index)
    {
        i1e0.Set(index);
        const ECBase::ECString &name = *(*d2a8.GetValueAddress())[i1e0.Get()]->name.GetValueAddress();
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        features->str6C20 = name;
        b258.Set(false);
        b268.Set(false);
    }
    return true;
}

// FUNCTION: 0x0061B590
bool GUI::GUILogin::StoreAccountCreationDetails()
{
    if (EclipseGame::Get() != 0)
    {
        int countryIndex = i1e0.Get();
        GUIISOEntry *country = (*d2a8.GetValueAddress())[countryIndex];
        int languageIndex = i1f0.Get();
        GUIISOEntry *language = (*d2c4.GetValueAddress())[languageIndex];
        bool flag = b210.Get();
        EclipseGame::Get()->GetOnlineFeatures()->subscribeToNewsletter = flag;
        EclipseGame::Get()->GetOnlineFeatures()->CreateAccount(
            *s110.GetValueAddress(), *s138.GetValueAddress(), i198.Get(), i188.Get(), i1a8.Get(),
            *country->name.GetValueAddress(), *language->name.GetValueAddress(), b220.Get(), 0);
        return true;
    }
    return false;
}

// FUNCTION: 0x0061B760
void GUI::GUILogin::SetTOSText(void *text)
{
    int len = GUTF8Util::GetLength((const char *)text, -1);
    ECBase::ECString s;
    s.resize(len);
    GUTF8Util::DecodeString((wchar_t *)s.c_str(), (const char *)text, -1);
    s230.Set(s);
    b278.Set(true);
}

// FUNCTION: 0x0061B830
void GUI::GUILogin::RegisterHandler_DoLoginMessage()
{
    Handler *h = new Handler();
    if ((DoLoginMessage::GetType::s_guard & 1) == 0)
    {
        DoLoginMessage::GetType::s_guard = DoLoginMessage::GetType::s_guard | 1;
        DoLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&DoLoginMessage::s_classInfo, (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLogoutMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061B8B0;

template <> inline Handler_0x0061B8B0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoLogoutMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoLogoutMessage);
}

// FUNCTION: 0x0061B8B0
void GUI::GUILogin::RegisterHandler_DoLogoutMessage()
{
    Handler_0x0061B8B0 *h = new Handler_0x0061B8B0();
    if ((DoLogoutMessage::GetType::s_guard & 1) == 0)
    {
        DoLogoutMessage::GetType::s_guard = DoLogoutMessage::GetType::s_guard | 1;
        DoLogoutMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&DoLogoutMessage::s_classInfo, (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCancelLoginMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061B930;

template <> inline Handler_0x0061B930::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoCancelLoginMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoCancelLoginMessage);
}

// FUNCTION: 0x0061B930
void GUI::GUILogin::RegisterHandler_DoCancelLoginMessage()
{
    Handler_0x0061B930 *h = new Handler_0x0061B930();
    if ((DoCancelLoginMessage::GetType::s_guard & 1) == 0)
    {
        DoCancelLoginMessage::GetType::s_guard = DoCancelLoginMessage::GetType::s_guard | 1;
        DoCancelLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&DoCancelLoginMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ErrorResultMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061B9B0;

template <> inline Handler_0x0061B9B0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const ErrorResultMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_ErrorResultMessage);
}

// FUNCTION: 0x0061B9B0
void GUI::GUILogin::RegisterHandler_ErrorResultMessage()
{
    Handler_0x0061B9B0 *h = new Handler_0x0061B9B0();
    if ((ErrorResultMessage::GetType::s_guard & 1) == 0)
    {
        ErrorResultMessage::GetType::s_guard = ErrorResultMessage::GetType::s_guard | 1;
        ErrorResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ErrorResultMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, BeginAccountCreationFlowMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BA30;

template <> inline Handler_0x0061BA30::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const BeginAccountCreationFlowMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage);
}

// FUNCTION: 0x0061BA30
void GUI::GUILogin::RegisterHandler_BeginAccountCreationFlowMessage()
{
    Handler_0x0061BA30 *h = new Handler_0x0061BA30();
    if ((BeginAccountCreationFlowMessage::GetType::s_guard & 1) == 0)
    {
        BeginAccountCreationFlowMessage::GetType::s_guard = BeginAccountCreationFlowMessage::GetType::s_guard | 1;
        BeginAccountCreationFlowMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&BeginAccountCreationFlowMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateCountrySelectionMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BAB0;

template <> inline Handler_0x0061BAB0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const UpdateCountrySelectionMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_UpdateCountrySelectionMessage);
}

// FUNCTION: 0x0061BAB0
void GUI::GUILogin::RegisterHandler_UpdateCountrySelectionMessage()
{
    Handler_0x0061BAB0 *h = new Handler_0x0061BAB0();
    if ((UpdateCountrySelectionMessage::GetType::s_guard & 1) == 0)
    {
        UpdateCountrySelectionMessage::GetType::s_guard = UpdateCountrySelectionMessage::GetType::s_guard | 1;
        UpdateCountrySelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&UpdateCountrySelectionMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateLanguageSelectionMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BB30;

template <> inline Handler_0x0061BB30::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const UpdateLanguageSelectionMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage);
}

// FUNCTION: 0x0061BB30
void GUI::GUILogin::RegisterHandler_UpdateLanguageSelectionMessage()
{
    Handler_0x0061BB30 *h = new Handler_0x0061BB30();
    if ((UpdateLanguageSelectionMessage::GetType::s_guard & 1) == 0)
    {
        UpdateLanguageSelectionMessage::GetType::s_guard = UpdateLanguageSelectionMessage::GetType::s_guard | 1;
        UpdateLanguageSelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&UpdateLanguageSelectionMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, AcceptTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061BBB0;

template <> inline Handler_0x0061BBB0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const AcceptTOSMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_AcceptTOSMessage);
}

// FUNCTION: 0x0061BBB0
void GUI::GUILogin::RegisterHandler_AcceptTOSMessage()
{
    Handler_0x0061BBB0 *h = new Handler_0x0061BBB0();
    if ((AcceptTOSMessage::GetType::s_guard & 1) == 0)
    {
        AcceptTOSMessage::GetType::s_guard = AcceptTOSMessage::GetType::s_guard | 1;
        AcceptTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&AcceptTOSMessage::s_classInfo, (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, HandleOptionChangesMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BC30;

template <> inline Handler_0x0061BC30::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const HandleOptionChangesMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_HandleOptionChangesMessage);
}

// FUNCTION: 0x0061BC30
void GUI::GUILogin::RegisterHandler_HandleOptionChangesMessage()
{
    Handler_0x0061BC30 *h = new Handler_0x0061BC30();
    if ((HandleOptionChangesMessage::GetType::s_guard & 1) == 0)
    {
        HandleOptionChangesMessage::GetType::s_guard = HandleOptionChangesMessage::GetType::s_guard | 1;
        HandleOptionChangesMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&HandleOptionChangesMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, SetForwardingIdMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061BCB0;

template <> inline Handler_0x0061BCB0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const SetForwardingIdMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_SetForwardingIdMessage);
}

// FUNCTION: 0x0061BCB0
void GUI::GUILogin::RegisterHandler_SetForwardingIdMessage()
{
    Handler_0x0061BCB0 *h = new Handler_0x0061BCB0();
    if ((SetForwardingIdMessage::GetType::s_guard & 1) == 0)
    {
        SetForwardingIdMessage::GetType::s_guard = SetForwardingIdMessage::GetType::s_guard | 1;
        SetForwardingIdMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SetForwardingIdMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x0061BD50
GUIISOEntry::GUIISOEntry(void *isoCode, void *displayName) : name(ECBase::ECString()), m80(ECBase::ECString())
{
    AddNamedMember(L"ISOCode", &name);
    AddNamedMember(L"Name", &m80);
    name.Set(*static_cast<const ECBase::ECString *>(isoCode));
    m80.Set(*static_cast<const ECBase::ECString *>(displayName));
}

// FUNCTION: 0x0061BF10
bool GUI::GUILogin::HandleMessage_DoCreateAccountMessage(void *message)
{
    if (b258.Get() && b268.Get())
    {
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->accountCreationAvailable != 0)
        {
            if (!flag309)
            {
                EclipseGame::Get()->GetOnlineFeatures()->AcceptTermsOfService(b258.Get());
                flag309 = true;
            }
            else
            {
                return StoreAccountCreationDetails();
            }
        }
        return true;
    }
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        PopupData popup;
        popup.first.AssignText(*LocString(0x5b68a).GetText());
        *(unsigned char *)&popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUILogin.ErrorResult");
        gui->ShowPopup(&popup);
    }
    return false;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCreateAccountMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061C090;

template <> inline Handler_0x0061C090::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoCreateAccountMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoCreateAccountMessage);
}

// FUNCTION: 0x0061C090
void GUI::GUILogin::RegisterHandler_DoCreateAccountMessage()
{
    Handler_0x0061C090 *h = new Handler_0x0061C090();
    if ((DoCreateAccountMessage::GetType::s_guard & 1) == 0)
    {
        DoCreateAccountMessage::GetType::s_guard = DoCreateAccountMessage::GetType::s_guard | 1;
        DoCreateAccountMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&DoCreateAccountMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x0061C2C0
void GUI::GUILogin::SelectDefaultCountry()
{
    i200.Set(0);
    ECBase::ECDynArray<GUIISOEntry *> languages(*d2c4.GetValueAddress());
    ECBase::ECString setting(*g_ClientOptions->attr118.GetValueAddress());
    ECBase::ECString code = setting.ToUpperAscii().CheckedSubstring(0, 2);
    int count = languages.InlineSize();
    for (unsigned int i = 0; (int)i < count; ++i)
    {
        if (languages[i]->name.GetValueAddress()->operator==(code))
        {
            i200.Set(i);
            break;
        }
    }
}

// FUNCTION: 0x0061C4C0
void GUI::GUILogin::ClearCountryList()
{
    d2a8.GetValueAddress()->DestroyAll(0);
    d2a8.NotifyObservers();
}

// FUNCTION: 0x0061C4F0
void GUI::GUILogin::ClearLanguageList()
{
    d2c4.GetValueAddress()->DestroyAll(0);
    d2c4.NotifyObservers();
}

// FUNCTION: 0x0061C520
void GUI::GUILogin::AddCountryEntry(const char *code, const char *name, bool select)
{
    ECBase::ECString wideName;
    ECBase::ECString wideCode(code);
    wideName.resize(GUTF8Util::GetLength(name, -1));
    GUTF8Util::DecodeString((wchar_t *)wideName.c_str(), name, -1);
    GUIISOEntry *entry = new GUIISOEntry(&wideCode, &wideName);
    ECBase::ECDynArray<GUIISOEntry *> *list = d2a8.GetValueAddress();
    list->push_back(entry);
    d2a8.NotifyObservers();
    if (select == true)
    {
        i1e0.Set(d2a8.GetValueAddress()->InlineSize() - 1);
    }
}

// FUNCTION: 0x0061C680
void GUI::GUILogin::AddLanguageEntry(const ECBase::ECString &isoCode, unsigned int stringRef)
{
    LocString text(stringRef);
    GUIISOEntry *entry = new GUIISOEntry((void *)&isoCode, text.GetText());
    ECBase::ECDynArray<GUIISOEntry *> *list = d2c4.GetValueAddress();
    list->push_back(entry);
    d2c4.NotifyObservers();
}

// FUNCTION: 0x0061C760
GUI::GUILogin::~GUILogin()
{
    ClearCountryList();
    ClearLanguageList();
}

// FUNCTION: 0x0061C980
Messages::ClassInfo *GUI::GUILogin::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0061C9B0
int GUI::GUIScene::RegisterClass()
{
    Messages::ClassInfo *info = static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)();
    if (info->id == -1)
    {
        return SmartObject::RegisterClass();
    }
    return reinterpret_cast<int>(info);
}

// FUNCTION: 0x0061C9D0
GUI::GUIScene::GUIScene(const GUIScene &other)
    : SmartData::SmartObject(other), name(other.name), filename(other.filename), layer(other.layer),
      behaviourMask(other.behaviourMask), movieFlags(other.movieFlags), cached(other.cached), system(other.system),
      shown(other.shown), hiddenKept(other.hiddenKept), field_0xBE(other.field_0xBE), field_0xBF(other.field_0xBF)
{
}

// FUNCTION: 0x0061CAE0
Messages::ClassInfo *GUI::GUIScene::GetClassInfo()
{
    return static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)();
}

// FUNCTION: 0x0061CAF0
SmartData::SmartObject *GUI::GUIScene::Clone()
{
    return new GUIScene(*this);
}

// FUNCTION: 0x0061CBE0
GUI::GUILogin::GUILogin(const GUILogin &other)
    : GUIScene(other), s0c0(other.s0c0), sE8(other.sE8), s110(other.s110), s138(other.s138), s160(other.s160),
      i188(other.i188), i198(other.i198), i1a8(other.i1a8), s1b8(other.s1b8), i1e0(other.i1e0), i1f0(other.i1f0),
      i200(other.i200), b210(other.b210), b220(other.b220), s230(other.s230), b258(other.b258), b268(other.b268),
      b278(other.b278), b288(other.b288), i298(other.i298), d2a8(other.d2a8), d2c4(other.d2c4), s2e0(other.s2e0)
{
    flag308 = other.flag308;
    flag309 = other.flag309;
    flag30a = other.flag30a;
}

// FUNCTION: 0x0061CE40
SmartData::SmartObject *GUI::GUILogin::Clone()
{
    return new GUILogin(*this);
}

// FUNCTION: 0x0061CEB0
bool GUI::GUILogin::HandleLoginState(int status)
{
    if (!g_clientExoApp)
    {
        return true;
    }
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (!gui)
    {
        return true;
    }
    switch (status)
    {
    case 1:
        if (!EclipseGame::Get()->GetOnlineFeatures()->prcRebootFlag)
        {
            gui->CloseScene(0x31);
        }
        if (!flag308)
        {
            gui->HideAndUnstack(0x27);
            s0c0.Set(*LocString(0x5b689).GetText());
            sE8.Set(*LocString(0x5faa1).GetText());
            i298.Set(0);
        }
        else
        {
            gui->HideAndUnstack(0x33);
            s0c0.Set(*LocString(0x5b689).GetText());
            sE8.Set(*LocString(0x5b68c).GetText());
            i298.Set(0);
            unsigned int scene = 0x27;
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            reinterpret_cast<std::vector<unsigned int> &>(features->vec11C).push_back(scene);
        }
        flag308 = false;
        flag309 = false;
        b258.Set(false);
        b268.Set(false);
        break;
    case 5:
        if (!EclipseGame::Get())
        {
            break;
        }
        gui->CloseScene(0x31);
        s0c0.Set(*LocString(0x5b68d).GetText());
        sE8.Set(*LocString(0x5b68e).GetText());
        i298.Set(1);
        gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
        {
            GUIScene *scene;
            GameModeController *controller;
            if (gui && (scene = gui->Scene(0x27)) && !scene->shown && g_clientExoApp &&
                (controller = g_clientExoApp->gameModeController) && controller->currentMode == 8)
            {
                OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
                if (features->hasLoggedIn.Get())
                {
                    PopupData popup;
                    popup.first.AssignText(*LocString(0x5b68e).GetText());
                    *(bool *)&popup.showInputBox = false;
                    popup.locs28[0].SetStringId(0x4f76b);
                    popup.slots[0].Assign(L"GUILogin.ErrorResult");
                    gui->ShowPopup(&popup);
                }
            }
        }
        if (g_clientExoApp->GetParty())
        {
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddConnectionLostAlert();
        }
        break;
    case 6:
        if (!EclipseGame::Get())
        {
            break;
        }
        gui->CloseScene(0x31);
        s0c0.Set(*LocString(0x5b68f).GetText());
        sE8.Set(*LocString(0x5b690).GetText());
        i298.Set(1);
        if (g_clientExoApp->GetParty())
        {
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddConnectionLostAlert();
        }
        break;
    case 7: {
        gui->CloseScene(0x31);
        gui->HideAndUnstack(0x33);
        flag308 = false;
        flag309 = false;
        b258.Set(false);
        b268.Set(false);
        ECBase::ECString text(*LocString(0x5b68e).GetText());
        PopupData popup;
        popup.first.AssignText(text);
        *(bool *)&popup.showInputBox = false;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUI.DialogBoxClosed");
        gui->ShowPopup(&popup);
        break;
    }
    }
    return true;
}

// FUNCTION: 0x0061D540
bool GUI::GUILogin::HandleMessage_CancelAccountCreationMessage(void *message)
{
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    unsigned int id;
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        gui->HideAndUnstack(0x33);
        EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
        id = 0x27;
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        reinterpret_cast<std::vector<unsigned int> &>(features->vec11C).push_back(id);
        flag308 = false;
        flag309 = false;
        b258.Set(false);
        b268.Set(false);
    }
    s138.Set(L"");
    return true;
}

// FUNCTION: 0x0061D650
bool GUI::GUILogin::HandleMessage_ViewTOSMessage(void *message)
{
    ResetTOSText();
    EclipseGame::Get()->GetOnlineFeatures()->RequestTermsOfService();
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        unsigned int id = 0x35;
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        reinterpret_cast<std::vector<unsigned int> &>(features->vec11C).push_back(id);
    }
    return true;
}

// FUNCTION: 0x0061D6B0
bool GUI::GUILogin::HandleMessage_CancelTOSMessage(void *message)
{
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (EclipseGame::Get() != 0 && gui != 0)
    {
        b258.Set(false);
        b268.Set(false);
        gui->HideAndUnstack(0x35);
        if (!flag308)
        {
            EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
            unsigned int id = 0x27;
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            reinterpret_cast<std::vector<unsigned int> &>(features->vec11C).push_back(id);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x0061D750
void GUI::GUILogin::FillLanguageList()
{
    AddLanguageEntry("EN", 0x5fece);
    AddLanguageEntry("FR", 0x5fecf);
    AddLanguageEntry("DE", 0x5fed0);
    AddLanguageEntry("IT", 0x5fed1);
    AddLanguageEntry("ES", 0x5fed2);
    AddLanguageEntry("PL", 0x5fed3);
    AddLanguageEntry("RU", 0x5ff00);
    AddLanguageEntry("HU", 0x5ff01);
    AddLanguageEntry("CS", 0x5ff02);
    SelectDefaultCountry();
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelAccountCreationMessage,
                                                        &GUI::GUILogin::HandleMessage>
    Handler_0x0061E3F0;

template <> inline Handler_0x0061E3F0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const CancelAccountCreationMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_CancelAccountCreationMessage);
}

// FUNCTION: 0x0061E3F0
void GUI::GUILogin::RegisterHandler_CancelAccountCreationMessage()
{
    Handler_0x0061E3F0 *h = new Handler_0x0061E3F0();
    if ((CancelAccountCreationMessage::GetType::s_guard & 1) == 0)
    {
        CancelAccountCreationMessage::GetType::s_guard = CancelAccountCreationMessage::GetType::s_guard | 1;
        CancelAccountCreationMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&CancelAccountCreationMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ViewTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061E470;

template <> inline Handler_0x0061E470::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const ViewTOSMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_ViewTOSMessage);
}

// FUNCTION: 0x0061E470
void GUI::GUILogin::RegisterHandler_ViewTOSMessage()
{
    Handler_0x0061E470 *h = new Handler_0x0061E470();
    if ((ViewTOSMessage::GetType::s_guard & 1) == 0)
    {
        ViewTOSMessage::GetType::s_guard = ViewTOSMessage::GetType::s_guard | 1;
        ViewTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ViewTOSMessage::s_classInfo, (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelTOSMessage, &GUI::GUILogin::HandleMessage>
    Handler_0x0061E4F0;

template <> inline Handler_0x0061E4F0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const CancelTOSMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_CancelTOSMessage);
}

// FUNCTION: 0x0061E4F0
void GUI::GUILogin::RegisterHandler_CancelTOSMessage()
{
    Handler_0x0061E4F0 *h = new Handler_0x0061E4F0();
    if ((CancelTOSMessage::GetType::s_guard & 1) == 0)
    {
        CancelTOSMessage::GetType::s_guard = CancelTOSMessage::GetType::s_guard | 1;
        CancelTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&CancelTOSMessage::s_classInfo, (unsigned int)h);
}

// FUNCTION: 0x0061E590
void GUI::GUILogin::ShowErrorResult(int result, int a, const wchar_t *b)
{
    if (!g_clientExoApp)
    {
        return;
    }
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (!gui)
    {
        return;
    }
    ECBase::ECString errorText;
    if (!EclipseGame::Get()->GetOnlineFeatures()->prcRebootFlag)
    {
        gui->CloseScene(0x31);
    }
    else
    {
        EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
    }
    PopupData popup;
    bool show = !gui->Scene(0x27)->shown;
    switch (result)
    {
    case -205:
    case -203:
        HandleLoginState(5);
        return;
    case -204:
        HandleLoginState(6);
        break;
    case 122:
        popup.first.AssignText(*LocString(0x5b68b).GetText());
        show = true;
        goto display;
    case 21:
        errorText = EclipseGame::Get()->GetOnlineFeatures()->GetErrorMessage(21, a, (int)b);
        popup.first.AssignText(errorText);
        if (flag308)
        {
            EclipseGame::Get()->GetOnlineFeatures()->CancelLogin();
            flag309 = false;
        }
        goto display;
    default:
        errorText = EclipseGame::Get()->GetOnlineFeatures()->GetErrorMessage(result, a, (int)b);
        popup.first.AssignText(errorText);
        show = true;
    display:
        *(unsigned char *)&popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUILogin.ErrorResult");
        if (show)
        {
            gui->ShowPopup(&popup);
        }
    }
}

// FUNCTION: 0x0061E850
void GUI::GUILogin::RegisterMessageHandlers()
{
    GUILogin *self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_DoLoginMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_DoLogoutMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_DoCancelLoginMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_ErrorResultMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_BeginAccountCreationFlowMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_UpdateCountrySelectionMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_UpdateLanguageSelectionMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_DoCreateAccountMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_CancelAccountCreationMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_ViewTOSMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_CancelTOSMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_AcceptTOSMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_HandleOptionChangesMessage();
    self = (GUILogin *)MessageRegistry::Get();
    self->RegisterHandler_SetForwardingIdMessage();
}

// The executable leaves the return value unspecified.
#pragma warning(push)
#pragma warning(disable : 4715 4716)

// FUNCTION: 0x0061E900
int GUI::GUILogin::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUILogin::RegisterMessageHandlers();
    }
} // HACK(0x0061E900): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

#pragma warning(pop)

// FUNCTION: 0x0061E950
GUI::GUILogin::GUILogin()
    : GUIScene(L"Login", L"login", 6, 0, 0x20), d2a8(ECBase::ECDynArray<GUIISOEntry *>(0)),
      d2c4(ECBase::ECDynArray<GUIISOEntry *>(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUILogin", this);

    AddNamedMember(L"LoginTitle", &s0c0);
    AddNamedMember(L"LoginDescription", &sE8);
    AddNamedMember(L"Email", &s110);
    AddNamedMember(L"Password", &s138);
    AddNamedMember(L"Password2", &s160);
    AddNamedMember(L"DOBDay", &i188);
    AddNamedMember(L"DOBMonth", &i198);
    AddNamedMember(L"DOBYear", &i1a8);
    AddNamedMember(L"Language", &s1b8);
    AddNamedMember(L"CountryIndex", &i1e0);
    AddNamedMember(L"LanguageIndex", &i1f0);
    AddNamedMember(L"LocaleLanguageIndex", &i200);
    AddNamedMember(L"BWContact", &b210);
    AddNamedMember(L"Contact", &b220);
    AddNamedMember(L"TOSText", &s230);
    AddNamedMember(L"TOSAgree", &b258);
    AddNamedMember(L"TOSRead", &b268);
    AddNamedMember(L"TOSLoaded", &b278);
    AddNamedMember(L"CustomLanguageSelected", &b288);
    AddNamedMember(L"LoginReason", &i298);
    AddNamedMember(L"CountryList", &d2a8);
    AddNamedMember(L"LanguageList", &d2c4);
    AddNamedMember(L"ForwardingPurchaseId", &s2e0);

    MessageFactoryRegistry::Get()->RegisterText<DoLoginMessage>(L"DoLoginMessage");
    MessageFactoryRegistry::Get()->RegisterText<DoLogoutMessage>(L"DoLogoutMessage");
    MessageFactoryRegistry::Get()->RegisterText<DoCancelLoginMessage>(L"DoCancelLoginMessage");
    MessageFactoryRegistry::Get()->RegisterText<ErrorResultMessage>(L"ErrorResultMessage");
    MessageFactoryRegistry::Get()->RegisterText<BeginAccountCreationFlowMessage>(L"BeginAccountCreationFlowMessage");
    MessageFactoryRegistry::Get()->RegisterText<UpdateCountrySelectionMessage>(L"UpdateCountrySelectionMessage");
    MessageFactoryRegistry::Get()->RegisterText<UpdateLanguageSelectionMessage>(L"UpdateLanguageSelectionMessage");
    MessageFactoryRegistry::Get()->RegisterText<DoCreateAccountMessage>(L"DoCreateAccountMessage");
    MessageFactoryRegistry::Get()->RegisterText<CancelAccountCreationMessage>(L"CancelAccountCreationMessage");
    MessageFactoryRegistry::Get()->RegisterText<ViewTOSMessage>(L"ViewTOSMessage");
    MessageFactoryRegistry::Get()->RegisterText<CancelTOSMessage>(L"CancelTOSMessage");
    MessageFactoryRegistry::Get()->RegisterText<AcceptTOSMessage>(L"AcceptTOSMessage");
    MessageFactoryRegistry::Get()->RegisterText<HandleOptionChangesMessage>(L"HandleOptionChangesMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetForwardingIdMessage>(L"SetForwardingIdMessage");

    s2e0.Set(L"");
    flag308 = false;
    flag309 = false;
    flag30a = 0;
    sE8.Set(L"");
    i1e0.Set(0);
    i1f0.Set(0);
    i200.Set(0);
    b278.Set(false);
    b288.Set(false);
    b210.Set(true);
}
