// The original translation unit of the object 0x00692DF0..0x00694210 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "TutorialControl.h"
#include "MapWithDescriptor.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "SaveLoadProxy.h"
#include "GameModeCharGen.h"
#include "GameModeController.h"
#include "GameModeGUI.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIPartyPicker.h"
#include "InputModes.h"
#include "MessageRegistry.h"
#include "ConsumeTutorialMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/MessageReceiver.h"
#include "PlotManager.h"
#include "SmartData/TokenManager.h"

unsigned int ConsumeTutorialMessage::GetType::s_guard;

Messages::ClassInfo TutorialControl::s_classInfo = {-1, 0};

extern CClientOptions *g_ClientOptions;

static __forceinline void PushInputMode(const ECBase::ECString &name)
{
    InputModes::Get()->Push(&name);
}

static __forceinline void MarkAsSeen(CClientOptions *opt, int mode)
{
    unsigned bit = 1u << (mode - 1);
    int marked = opt->attr1C8.Get() | bit;
    opt->attr1C8.Set(marked);
}

static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    manager->ClearObject(manager->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void DeliverEvent(CCObject *creature, CScriptEvent *&ev, const ECBase::ECString &script);

static __forceinline void InvokePopup(IGUISystem *gui, const ECBase::ECString &function,
                                      const ECBase::ECString &argument);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<TutorialControl, ConsumeTutorialMessage,
                                                        &TutorialControl::HandleMessage>
    TutorialHandler;

template <> inline TutorialHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&TutorialControl::HandleMessage_ConsumeTutorialMessage);
}

// FUNCTION: 0x00692DF0
void Messages::MessageReceiver::CallInitMessageReceiver()
{
    RegisterClass();
}

// FUNCTION: 0x00692E00
inline __declspec(noinline) Messages::ClassInfo *TutorialControl::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// FUNCTION: 0x00692E60
void TutorialControl::SetEnabled(bool enabled)
{
    if (enabled != this->enabled.Get())
    {
        this->enabled.Set(enabled);
    }
}

// FUNCTION: 0x00692E90
void TutorialControl::ForScript_SetTrainingMode(int mode)
{
    while (mode != 0)
    {
        CClientOptions *opt = g_ClientOptions;
        if (!opt->attr98.Get())
        {
            mode = 0;
        }
        else if (mode > 32)
        {
            mode = 0;
            break;
        }
        unsigned bit = 1u << (mode - 1);
        if (!(bit & opt->attr1C8.Get()))
            break;
        mode = 0;
    }
    if (mode == trainingMode)
        return;

    trainingStep.Set(0);
    waitEventKind = 0;
    waitEventArg = 0;
    if (trainingMode)
    {
        MarkAsSeen(g_ClientOptions, trainingMode);
        g_ClientOptions->SaveToDragonAgeIni();
        g_ClientOptions->CopyToSaved(true);
    }
    if (mode)
    {
        int gm = g_clientExoApp->GetGameMode();
        if (gm == 0 || gm == 1)
        {
            g_clientExoApp->SetPaused(true, false);
            PushInputMode(L"TrainingTutorialMode");
        }
        trainingMode = mode;
        CCCreature *creature = g_clientExoApp->GetControlledCreature();
        if (creature)
        {
            CScriptEvent *ev = new CScriptEvent;
            ev->type = 0x423;
            ev->SetInteger(0, mode);
            DeliverEvent(creature, ev, L"genev_tutorial");
        }
    }
    else
    {
        trainingMode = 0;
        GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
        if (gui)
            gui->SetAllGuiHighlights(false);
        InputModes::Get()->Pop(L"TrainingTutorialMode");
        int gm = g_clientExoApp->GetGameMode();
        if (gm == 0 || gm == 1)
        {
            g_clientExoApp->SetPaused(false, false);
        }
        else if (gm == 3)
        {
            GameModeGUI *m = static_cast<GameModeGUI *>(g_clientExoApp->gameModeController->modes[3]);
            if (m)
                m->wasPaused = false;
        }
        else if (gm == 11)
        {
            GameModeCharGen *m = static_cast<GameModeCharGen *>(g_clientExoApp->gameModeController->modes[11]);
            if (m)
                m->wasPaused = false;
        }
        else if (gm == 12)
        {
            GUI::GUIPartyPicker *window = static_cast<GUI::GUIPartyPicker *>(g_clientExoApp->guiSystem->Scene(0x1b));
            if (window)
                window->wasPaused = 0;
        }
    }
    g_clientExoApp->saveLoadProxy->PublishSavingEnabled();
    g_clientExoApp->guiSystem->OnGameModeChanged();
}

// FUNCTION: 0x00693190
void TutorialControl::ForScript_BeginTrainingStep(int step, int eventType, int eventArg)
{
    waitEventKind = eventType;
    waitEventArg = eventArg;
    trainingStep.Set(step);
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        gui->SetAllGuiHighlights(false);
    }
}

// FUNCTION: 0x006931E0
void TutorialControl::RefreshPopup()
{
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        InvokePopup(gui, L"PopupLayer.RefreshTrainingTutorial", L"");
    }
}

// FUNCTION: 0x00693290
void TutorialControl::SendEvent(int type, CScriptEvent *ev)
{
    if (ev == 0 || reinterpret_cast<int>(ev) == waitEventArg)
    {
        if (trainingMode != 0 && waitEventKind == type)
        {
            CCObject *creature = g_clientExoApp->GetControlledCreature();
            if (creature != 0)
            {
                ev = new CScriptEvent();
                ev->type = type;
                ev->SetInteger(0, trainingMode);
                DeliverEvent(creature, ev, L"genev_tutorial");
            }
        }
    }
}

static __forceinline void DeliverEvent(CCObject *creature, CScriptEvent *&ev, const ECBase::ECString &script)
{
    creature->DeliverEventScript(ev, const_cast<ECBase::ECString *>(&script));
}

static __forceinline void InvokePopup(IGUISystem *gui, const ECBase::ECString &function,
                                      const ECBase::ECString &argument)
{
    gui->InvokeOnScene(0x1e, const_cast<ECBase::ECString *>(&function), const_cast<ECBase::ECString *>(&argument));
}

// FUNCTION: 0x00693390
Tutorial::Tutorial(void *title, void *text, void *codexResRef)
    : attr58(*static_cast<const LocString *>(title)), attr8c(*static_cast<const LocString *>(text)),
      attrC0(*static_cast<const ECBase::ECString *>(codexResRef))
{
    AddNamedMember(L"Title", &attr58);
    AddNamedMember(L"Text", &attr8c);
    AddNamedMember(L"CodexResRef", &attrC0);
}

// FUNCTION: 0x00693590 Tutorial::~Tutorial
static __forceinline unsigned int TutorialCount(const ECBase::ECDynArray<Tutorial *> &tutorials, Tutorial **first)
{
    return first == 0 ? 0 : static_cast<unsigned int>(tutorials.RawLast() - first);
}

typedef ECBase::ECDynArray<Tutorial *> TutorialArray;

static __forceinline unsigned PendingTutorialCount(Tutorial **const &first, Tutorial **const &last)
{
    return first == 0 ? 0 : static_cast<unsigned>(last - first);
}

static __forceinline unsigned PendingTutorialCountFrom(Tutorial **const &last, Tutorial **first)
{
    return first == 0 ? 0 : static_cast<unsigned>(last - first);
}

static __forceinline Tutorial *&PendingTutorialAt(TutorialArray *tutorials, unsigned index, Tutorial **first)
{
    Tutorial **const &last = tutorials->RawLastRef();
    if (first && index < PendingTutorialCountFrom(last, first))
    {
        if (!(index < PendingTutorialCountFrom(last, first)))
        {
            _invalid_parameter_noinfo();
        }
        return tutorials->RawFirstRef()[index];
    }
    return TutorialArray::s_default;
}

// Consume queued tutorials, notifying observers and clearing the tutorial pause
// when empty.
// FUNCTION: 0x00693630
bool TutorialControl::HandleMessage_ConsumeTutorialMessage(const ConsumeTutorialMessage &message)
{
    TutorialControl *self = this;
    SmartData::IAttribute *attr = &pendingList;
    TutorialArray *pending = pendingList.GetValueAddress();
    Tutorial *tutorial;
    do
    {
        if (PendingTutorialCount(pending->RawFirstRef(), pending->RawLastRef()) == 0)
        {
            break;
        }
        tutorial = PendingTutorialAt(pending, 0, pending->RawFirst());
        pendingList.GetValueAddressForChange()->RemoveAt(0);
        attr->NotifyObservers();
        if (tutorial != 0)
        {
            delete tutorial;
        }
        if (PendingTutorialCount(pending->RawFirstRef(), pending->RawLastRef()) == 0 && self->pausedByTutorial != 0)
        {
            self->pausedByTutorial = 0;
            int mode = g_clientExoApp->GetGameMode();
            if (mode == 0 || mode == 1)
            {
                g_clientExoApp->SetPaused(false, false);
            }
        }
    } while (message.flag4 != 0);
    return true;
}

// FUNCTION: 0x00693720 SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006937A0
template <>
inline void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial *> >::GetMemberName(
    ECBase::ECDynArray<Tutorial *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x00693820 SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x00693840 SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x00693870
template <> inline void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Tutorial *> >::GetValue()
{
    Tutorial **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x006938D0
void TutorialControl::RegisterHandler_ConsumeTutorialMessage()
{
    TutorialHandler *handler = new TutorialHandler();
    if ((ConsumeTutorialMessage::GetType::s_guard & 1) == 0)
    {
        ConsumeTutorialMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ConsumeTutorialMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &ConsumeTutorialMessage::s_classInfo,
                                                        handler);
}

// FUNCTION: 0x00693950
void TutorialControl::RegisterMessageHandlers()
{
    TutorialControl *self = (TutorialControl *)MessageRegistry::Get();
    self->RegisterHandler_ConsumeTutorialMessage();
}

static __forceinline std::vector<Tutorial *>::size_type TutorialVectorSize(const ECBase::ECDynArray<Tutorial *> *v)
{
    __pragma(inline_depth(0)) std::vector<Tutorial *>::size_type n = v->size();
    __pragma(inline_depth(255)) return n;
}

static __forceinline Tutorial *&TutorialElement(Tutorial **&first, unsigned int index)
{
    return first[index];
}

static __forceinline Tutorial *&TutorialAt(ECBase::ECDynArray<Tutorial *> &tutorials, unsigned int index)
{
    unsigned int count = TutorialCount(tutorials, tutorials.RawFirst());
    if (index < count)
    {
        Tutorial **&first = tutorials.RawFirstRef();
        return TutorialElement(first, index);
    }
    return ECBase::ECDynArray<Tutorial *>::s_default;
}

// FUNCTION: 0x00693960 SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

__forceinline void TutorialControl::InsertTutorial(Tutorial *tutorial, ECBase::ECString &resRef, unsigned int index)
{
    ECBase::ECDynArray<Tutorial *> *tutorials = pendingList.GetValueAddress();
    if (TutorialVectorSize(tutorials) > 0)
    {
        do
        {
            if (TutorialAt(*tutorials, index)->attrC0.GetValueAddress()->operator!=(&resRef))
            {
                tutorials->InsertAt(tutorial, index);
                return;
            }
            ++index;
        } while (index < TutorialVectorSize(tutorials));
    }
    tutorials->push_back(tutorial);
}

// FUNCTION: 0x006939E0
TutorialControl::TutorialControl()
    : pendingList(ECBase::ECDynArray<Tutorial *>(0)), enabled(false), pausedByTutorial(0), trainingMode(0),
      trainingStep(0), waitEventKind(0), waitEventArg(0)
{
    AddNamedMember(L"TutorialList", &pendingList);
    AddNamedMember(L"Enabled", &enabled);
    AddNamedMember(L"TrainingStep", &trainingStep);
    SmartData::TokenManager::Get()->RegisterToken(L"Tutorials", this);
}

void TutorialControl::ClearPendingFlag()
{
    pausedByTutorial = 0;
}

// FUNCTION: 0x00AD10B0 `dynamic initializer for 'DAT_00c35060''
// FUNCTION: 0x00AD6FB0 `dynamic atexit destructor for 'DAT_00c35060''
MapWithDescriptor DAT_00c35060((LocString()));

// FUNCTION: 0x00AD10E0 `dynamic initializer for 'DAT_00c35098''
// FUNCTION: 0x00AD6FC0 `dynamic atexit destructor for 'DAT_00c35098''
MapWithDescriptor DAT_00c35098((LocString()));

// FUNCTION: 0x00AD1110 `dynamic initializer for 'DAT_00c350d0''
// FUNCTION: 0x00AD6FD0 `dynamic atexit destructor for 'DAT_00c350d0''
MapWithDescriptor DAT_00c350d0((LocString()));

// FUNCTION: 0x00AD1140 `dynamic initializer for 'DAT_00c35108''
// FUNCTION: 0x00AD6FE0 `dynamic atexit destructor for 'DAT_00c35108''
MapWithDescriptor DAT_00c35108((LocString()));

// FUNCTION: 0x00693C60
inline Messages::ClassInfo *TutorialControl::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00693C70
inline void TutorialControl::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        TutorialControl::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00693C90 SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

template <> inline bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Tutorial *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x00693D10
TutorialControl::TutorialControl(const TutorialControl &other)
    : SmartObject(other), pendingList(other.pendingList), enabled(other.enabled),
      pausedByTutorial(other.pausedByTutorial), trainingMode(other.trainingMode), trainingStep(other.trainingStep),
      waitEventKind(other.waitEventKind), waitEventArg(other.waitEventArg)
{
}

// FUNCTION: 0x00693DE0
inline TutorialControl::~TutorialControl()
{
    pendingList.GetValueAddress()->DestroyAll(0);
    pendingList.NotifyObservers();
    ClearTokenObject(L"Tutorials");
    InputModes::Get()->Pop(L"TrainingTutorialMode");
}

#pragma inline_depth(1)
// FUNCTION: 0x00693F10
void TutorialControl::AddTutorial(ECBase::ECString guid, int flag)
{
    unsigned int index = 0;
    PlotManager *plotManager = g_clientExoApp->GetParty()->plotManager;
    if (plotManager)
    {
        LocString name = plotManager->GetPlotName(&guid);
        LocString text = plotManager->GetFlagJournalText(&guid, flag);
        bool allowPausing = plotManager->GetPlotAllowPausing(&guid);
        ECBase::ECString resRef = plotManager->GetPlotResRef(&guid);
        InsertTutorial(new Tutorial(&name, &text, &resRef), resRef, index);
        pendingList.NotifyObservers();
        GUI::GUIScene *popup = g_clientExoApp->guiSystem->Scene(0x1e);
        if (popup && !popup->shown)
            popup->OnShow();
        if (allowPausing)
        {
            int mode = g_clientExoApp->GetGameMode();
            if (mode == 0 || mode == 1)
            {
                pausedByTutorial = 1;
                g_clientExoApp->SetPaused(true, false);
            }
        }
    }
}

#pragma inline_depth()
// FUNCTION: 0x00694180
SmartData::SmartObject *TutorialControl::Clone()
{
    return (SmartData::SmartObject *)(new TutorialControl(*this));
}
