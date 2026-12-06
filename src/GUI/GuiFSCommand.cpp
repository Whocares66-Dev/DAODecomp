// The original translation unit of the object 0x0051B000..0x005229C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "PlayMovieMessage.h"
#include "MapWithDescriptor.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "StopMovieMessage.h"
#include "PushGUIScreenMessage.h"
#include "VC8StringOperations.h"

Messages::ClassInfo PushGUIScreenMessage::s_classInfo = {-1, 0};

unsigned int PushGUIScreenMessage::GetType::s_guard;

#include "ECBase/ECDynArray.h"
#include "CCModule.h"
#include "CSAreaList.h"
#include "ObjectTimer.h"
#include "SmartData/Attribute.h"
#include "EventListener.h"
#include <string>
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "CGameObject.h"
#include "CGameObjectArray.h"
#include "CResIFO.h"
#include "CResGFF.h"
#include "AIMaster.h"
#include "SharedCharacterStage.h"
#include "CResRef.h"
#include "Resources.h"
#include "CScriptEvent.h"
#include "CVirtualMachine.h"
#include "ScriptCache.h"
#include "CCArea.h"
#include "CCObject.h"
#include "ArmyControl.h"
#include "WorldMap.h"
#include "Journal.h"
#include "TutorialControl.h"
#include "Core/Vector.h"
#include "CClientExoApp.h"
#include "CCPlayer.h"
#include "CCCreature.h"
#include "SaveGame.h"
#include "Gff4/Field.h"
#include "Gff4/BlockRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "ScriptVariableTable.h"
#include "ModuleResourceManager.h"
#include "GameModeLoading.h"
#include "GameModeLoadingState.h"
#include "GameModeController.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "GameModeLoadingData.h"
#include "EclipseGame.h"
#include "AddInsManager.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "GroupHostility.h"
#include "CAmbientDialogManager.h"
#include "WorldDatabase.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "SpellRimSlots.h"
#include "GdaTables.h"
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"

template <>
inline __declspec(noinline) void ECBase::ECDynArray<EventListenerEntry *>::InsertAt(EventListenerEntry *const &value,
                                                                                    unsigned int index)
{
    if (index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
}

// The exe inlines the release (PreloadCifResources 0x00602780).
inline Resources::~Resources()
{
    Release();
}

typedef std::pair<ECBase::ECString, ECBase::ECString> MiniMapPair;

void __cdecl _invalid_parameter_noinfo();

extern const unsigned char DAT_00B593FA;

extern const unsigned char DAT_00B59402;

extern const bool DAT_00B59409;

extern const unsigned int DAT_00AF0468;

extern int g_timeBeforeDecay;

extern ECBase::ECString g_emptyString;

template <class T> static __forceinline T &DynArrayGetNoCheck(ECBase::ECDynArray<T> &arr, unsigned int i)
{
    if (i < arr.InlineSize())
    {
        _ReadWriteBarrier();
        return *(T *)(i * sizeof(T) + (char *)arr.RawFirstRef());
    }
    return ECBase::ECDynArray<T>::s_default;
}

template <class T> static __forceinline bool DynArrayIsValid(const ECBase::ECDynArray<T> &arr, unsigned int i)
{
    return arr.RawFirst() != 0 && i < arr.InlineSize();
}

template <class T> static __forceinline unsigned VolatileDynSize(volatile ECBase::ECDynArray<T> *arr)
{
    ECBase::ECDynArray<T> *nc = const_cast<ECBase::ECDynArray<T> *>(arr);
    T *p = *static_cast<T *volatile *>(&nc->RawFirstRef());
    return p ? (unsigned)(*static_cast<T *volatile *>(&nc->RawLastRef()) - p) : 0;
}

template <class T> static __forceinline T &VolatileDynAt(volatile ECBase::ECDynArray<T> *arr, unsigned index)
{
    if (index < VolatileDynSize(arr))
        return const_cast<ECBase::ECDynArray<T> *>(arr)->RawFirst()[index];
    return ECBase::ECDynArray<T>::s_default;
}

struct SmallImage
{
    unsigned char *data;
    unsigned size;
    SmallImage(void *d, unsigned s) : data((unsigned char *)d), size(s)
    {
    }
};

struct __declspec(align(16)) Align16
{
    float x, y, z, w;
};

struct ModuleIdInfo
{
    char id[32];
    int creator;
    unsigned version;
};

#include "GuiFSCommand.h"
#include "GUI/ScaleformManager.h"
#include "GUI/GUIManager.h"
#include <windows.h>
#include "InputModes.h"
#include "InputModeGroup.h"
#include "GuiMovie.h"
#include "GUTF8Util.h"
#include "gfx/GFxPlayer.h"
#include <vector>
#include "Input/InputNameTable.h"
#include "PartyTactics.h"
#include <stdlib.h>
#include "WideStringStream.h"
#include "CCItem.h"
#include "CCCreatureStats.h"
#include "GuiAbilityRecords.h"
#include "SmartData/TokenManager.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/MemberIterator.h"
#include "DateTimeLocalization.h"
#include "LocString.h"
#include "Input.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/PostedMessage.h"
#include <deque>
#include "ECBase/ECDynArrayOps.h"
// <windows.h> names these as macros; the class methods keep their own names
#undef SendMessage
#undef PostMessage

extern CRules *g_rules;

template <> void ECBase::ECDynArray<ECBase::ECString>::RemoveRange(unsigned int index, unsigned int count);

namespace Messages
{
// 0x00524BE0: the message a callback's text names, with its receiver
PostedMessage __cdecl FromCallbackText(const ECBase::ECString &text);

} // namespace Messages

// 0x0051C580, a free function (no header declares it yet): the cell at (row,
// column) as text
void Gui_Get2DACellAsString(C2DASource *table, ECBase::ECString *out, int row, int column);

// the column name's hash, inline: Crc32Wide over the lowered copy's characters
__forceinline unsigned int Hash(const ECBase::ECString &s)
{
    return Crc32Wide(s.c_str(), s.size());
}

// the column name's hash, inline: Crc32Wide over the lowered copy's characters
__forceinline unsigned int HashLower(const ECBase::ECString &s)
{
    return Crc32Wide(s.c_str(), s.size());
}

extern GUI::ScaleformManager *g_scaleformManager;

namespace Messages
{
void Post(void *message, void *receiver);

}

class GuiCursorHost
{
  public:
    int pad0[0xe4 / 4];
    ECBase::ECString cursor;
};

template __declspec(noinline) void std::basic_string<wchar_t, std::char_traits<wchar_t>,
                                                     ECMemory::StringAllocator<wchar_t> >::resize(size_type count);

// out of line in the exe (0x0051D2C0; ListMemberNames)
template __declspec(noinline) bool std::vector<ECBase::ECString>::empty() const;

void ReplaceDesignerTags(ECBase::ECString *text);

ECBase::ECDynArray<ECBase::ECString> g_guiContextStack(0);

// GUIManager::PlaySound (declared void*) takes the event name by reference
__forceinline void PlayEvent(const ECBase::ECString &eventName)
{
    GUI::GUIManager::Get()->PlaySound((void *)&eventName);
}

typedef std::vector<ECBase::ECString> GuiStringVector;

static __forceinline void EraseGuiStrings(GuiStringVector &strings, GuiStringVector::iterator first,
                                          GuiStringVector::iterator last)
{
    strings.erase(first, last);
}

#include "CClientOptions.h"
#include "CCParty.h"
#include "Eclipse/GroupedInputMappings.h"
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
#include "GUI/GUISystem.h"
#include "GUI/HighlightInfo.h"
#include "ECResMan/ResMan.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "ECFileAccess/Aliases.h"
#include "GUI/DragonAgeGUISystem.h"
#include "LockerUploadRequest.h"
#include "PopupData.h"

// From src/GUI/0x004CA960_Crc32.cpp
// Candidate for 0x004CA960 Crc32.

extern const unsigned int g_crc32Table[256];

extern CClientOptions *g_ClientOptions;

namespace CharGen
{
extern wchar_t *s_rimNames[2];

extern unsigned s_rimCount;

void ReleaseRims();

} // namespace CharGen

#include "GuiExternal.h"
#include "Ability.h"
#include "AbilityInstance.h"
#include "Endian.h"
#include "Messages/Message.h"

extern AddInsManager g_addInsManager;

template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type count);

static __forceinline SmartData::IAttribute *FindAttribute(const char *name)
{
    return SmartData::TokenManager::Get()->Find(name, 0);
}

static __forceinline void SetReturnValue(GuiMovie *movie, const GFxValue &value)
{
    movie->GetMovieView()->SetExternalInterfaceRetVal(value);
}

static __forceinline unsigned int GetObjectId(const GFxValue &arg)
{
    return (unsigned int)arg.GetNumber();
}

#include "Messages/GFxValueDataStream.h"
#include "SmartData/IAttribute.h"
#include "GuiCommands.h"

// the CRC of the narrowed name over the wide name's length: the narrow copy is
// made before the length is read
static __forceinline unsigned int HashName(const ECBase::PoolCharString &narrow, const ECBase::ECString &name)
{
    unsigned int length = name.length();
    return Crc32((const unsigned char *)narrow.c_str(), length);
}

static void __cdecl GetGameStateValue_NoOp(GuiMovie *, const char *)
{
}

// From src/Messaging/0x0051B000_PlayMovieMessage_PlayMovieMessage.cpp
// FUNCTION: 0x0051B000
PlayMovieMessage::PlayMovieMessage(const ECBase::ECString &text) : Messages::Message(), movieName(text)
{
}

// From
// src/Messaging/0x0051B060_PlayMovieMessage_PlayMovieMessage_constPlayMovieMessage.cpp
// FUNCTION: 0x0051B060
PlayMovieMessage::PlayMovieMessage(const PlayMovieMessage &other) : Messages::Message(other), movieName(other.movieName)
{
}

// From src/Messaging/0x0051B130_StopMovieMessage_StopMovieMessage.cpp
// FUNCTION: 0x0051B130
StopMovieMessage::StopMovieMessage(const ECBase::ECString &source) : Messages::Message(), text(source)
{
}

// From
// src/Messaging/0x0051B190_StopMovieMessage_StopMovieMessage_constStopMovieMessage.cpp
// FUNCTION: 0x0051B190
StopMovieMessage::StopMovieMessage(const StopMovieMessage &source) : Messages::Message(source), text(source.text)
{
}

// From
// src/Messaging/0x0051B200_PushGUIScreenMessage_PushGUIScreenMessage_FromName.cpp
// FUNCTION: 0x0051B200
PushGUIScreenMessage::PushGUIScreenMessage(const ECBase::ECString &text) : name(text)
{
}

// From src/Messaging/0x0051B260_PushGUIScreenMessage_GetType.cpp
// FUNCTION: 0x0051B260
void *PushGUIScreenMessage::GetType()
{
    if ((PushGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        PushGUIScreenMessage::GetType::s_guard = PushGUIScreenMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0051B2A0_PushGUIScreenMessage_InitType.cpp
// FUNCTION: 0x0051B2A0
void PushGUIScreenMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From
// src/Messaging/0x0051B300_PushGUIScreenMessage_PushGUIScreenMessage_constPushGUIScreenMessage.cpp
// FUNCTION: 0x0051B300
PushGUIScreenMessage::PushGUIScreenMessage(const PushGUIScreenMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// FUNCTION: 0x0051B370
ECBase::ECString CCModule::ForScript_GetName()
{
    return name;
}

// FUNCTION: 0x0051B3A0
void GuiFSCommand::Warning(int unused, const char *text)
{
    ECBase::ECString local(text);
}

// FUNCTION: 0x0051B3E0
void GuiFSCommand::AddTokenObserver(GuiMovie *movie, const char *name)
{
    ECBase::ECString whole(name);
    unsigned p = whole.find(L' ', 0);
    unsigned s = p + 1;
    unsigned q = whole.find(L' ', s);
    ECBase::ECString a = whole.CheckedSubstring(0, p);
    ECBase::ECString b = whole.CheckedSubstring(s, q - p - 1);
    ECBase::ECString c = whole.CheckedSubstring(q + 1, 0xffffffff);
    unsigned int result = movie->AddTokenObserver(&a, &c, &b);
    movie->SetFSCommandReturnValue(GFxValue((Double)result));
}

// FUNCTION: 0x0051B570
void GuiFSCommand::RemoveTokenObserver(GuiMovie *movie, const char *name)
{
    movie->RemoveTokenObserver(&ECBase::ECString(name));
}

// FUNCTION: 0x0051B5E0
void GuiFSCommand::SendMessage(int unused, const char *text)
{
    Messages::PostedMessage m = Messages::FromCallbackText(text);
    if (m.receiver && m.message)
        Messages::Send(m.message, m.receiver);
}

// FUNCTION: 0x0051B680
void GuiFSCommand::PostMessage(int unused, const char *text)
{
    Messages::PostedMessage m = Messages::FromCallbackText(text);
    MessageRegistry::Get()->Post(m);
}

// FUNCTION: 0x0051B720
void GuiFSCommand::LoadMovie(int unused, const char *name)
{
    g_scaleformManager->PreloadMovieDef(name);
}

// FUNCTION: 0x0051B790
void GuiFSCommand::PlayMovie(int unused, const char *name)
{
    Messages::Post(new PlayMovieMessage(name), g_scaleformManager);
}

// FUNCTION: 0x0051B840
void GuiFSCommand::HideGuiScene(int unused, const char *name)
{
    ECBase::ECString label(name);
    g_clientExoApp->GetGUISystem()->CloseScreen(label);
}

// LoadModule's add-in test and telemetry call take their strings by reference
// (temporaries built at the call)
__forceinline bool LoadModule_IsAddInEnabled(const ECBase::ECString &name)
{
    return g_addInsManager.IsEnabled(const_cast<ECBase::ECString *>(&name));
}

__forceinline void LoadModule_SendTelemetry(unsigned int a, unsigned int b, const ECBase::ECString &s, bool d)
{
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(a, b, const_cast<ECBase::ECString *>(&s), d);
}

// FUNCTION: 0x0051B8D0
void GuiFSCommand::LoadModule(GuiMovie *movie, const char *text)
{
    if (movie && text && EclipseGame::Get())
    {
        ECBase::ECString moduleName(text);
        ECBase::ECString screenName(movie->name);
        if (screenName.EqualsNoCase(L"startmenu2"))
        {
            if (moduleName.EqualsNoCase(L"single player") && LoadModule_IsAddInEnabled(L"DAO_PRC_EP_1"))
            {
                Messages::Send(&PushGUIScreenMessage(L"NewGame"), g_clientExoApp->GetGUISystem());
                return;
            }
            goto sendTelemetry;
        }
        else if (screenName.EqualsNoCase(L"ep1_NewGame"))
        {
        sendTelemetry:
            LoadModule_SendTelemetry('GAME', 'MCOP', text, false);
        }
    }
    g_clientExoApp->LoadModule(text, 0);
}

// FUNCTION: 0x0051BB50
void GuiFSCommand::QuitGame()
{
    EclipseGame::Get()->Shutdown();
}

// FUNCTION: 0x0051BB60
void GuiFSCommand::PlayGUISound(int unused, const char *text)
{
    ECBase::ECString full(text);
    unsigned pos = full.find(L' ', 0);
    ECBase::ECString name = full.CheckedSubstring(0, pos);
    int row = name.WideToLongSigned();
    ECBase::ECString column = full.CheckedSubstring(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->PlayGUISound(row, column);
}

// FUNCTION: 0x0051BC50
void GuiFSCommand::StopGUISound(int unused, const char *text)
{
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    ECBase::ECString first = str.CheckedSubstring(0, pos);
    int row = first.WideToLongSigned();
    ECBase::ECString column = str.CheckedSubstring(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->StopGUISound(row, column);
}

// FUNCTION: 0x0051BD40
void GuiFSCommand::SetValue(int unused, const char *text)
{
    ECBase::ECString s(text);
    unsigned pos = s.find(L' ', 0);
    ECBase::ECString name = s.CheckedSubstring(0, pos);
    ECBase::ECString value = s.CheckedSubstring(pos + 1, 0xffffffff);
    SmartData::IAttribute *attr = SmartData::TokenManager::Get()->Find(name, 0);
    if (attr != 0 && attr != &SmartData::g_nullAttribute)
        attr->SetFromText(&value);
}

// FUNCTION: 0x0051BE40
void GuiFSCommand::GetNumMembers(GuiMovie *movie, const char *name)
{
    SmartData::IAttribute *token = SmartData::TokenManager::Get()->Find(name, 0);
    if (token)
    {
        movie->SetFSCommandReturnValue(GFxValue((Double)token->GetMemberCount()));
    }
}

// FUNCTION: 0x0051BEE0
void GuiFSCommand::SetTimeScale(GuiMovie *movie, const char *text)
{
    ECBase::ECString str(text);
    movie->SetTimeScale(str.WideToFloat());
}

// FUNCTION: 0x0051BF70
void GuiFSCommand::CreateContext(int unused, const char *text)
{
    ECBase::ECString name(text);
    static_cast<InputModes *>(InputModes::Get())->DefineGroup(name);
}

// FUNCTION: 0x0051C000
void GuiFSCommand::ActivateContext(int unused, const char *text)
{
    ECBase::ECString name(text);
    static_cast<InputModes *>(InputModes::Get())->Push(&name);
}

// FUNCTION: 0x0051C090
void GuiFSCommand::DeactivateContext(int unused, const char *name)
{
    ECBase::ECString local(name);
    static_cast<InputModes *>(InputModes::Get())->Pop(local);
}

// FUNCTION: 0x0051C120
void GuiFSCommand::BlockGameStatesByDefault(int unused, const char *text)
{
    ECBase::ECString local(text);
    // Group's argument is pushed before Get is called: the call's arguments come
    // before its object.
    static_cast<InputModes *>(InputModes::Get())->Group(local).barUnlistedInputs = 1;
}

// FUNCTION: 0x0051C1B0
void GuiFSCommand::EnableGameMessage(int unused, const char *text)
{
    ECBase::ECString full(text);
    unsigned sp = full.find(L' ', 0);
    ECBase::ECString a = full.CheckedSubstring(0, sp);
    ECBase::ECString b = full.CheckedSubstring(sp + 1, -1);
    static_cast<InputModes *>(InputModes::Get())->Group(a).Allow(b);
}

// FUNCTION: 0x0051C2A0
void GuiFSCommand::BlockGameMessage(int unused, const char *text)
{
    ECBase::ECString full(text);
    unsigned pos = full.find(L' ', 0);
    ECBase::ECString first = full.CheckedSubstring(0, pos);
    ECBase::ECString second = full.CheckedSubstring(pos + 1, 0xffffffff);
    static_cast<InputModes *>(InputModes::Get())->Group(first).Bar(second);
}

// FUNCTION: 0x0051C390
void GuiFSCommand::BlockGameMessagesByDefault(int unused, const char *text)
{
    ECBase::ECString local(text);
    static_cast<InputModes *>(InputModes::Get())->Group(local).barUnlistedText = true;
}

// FUNCTION: 0x0051C420
void GuiFSCommand::SetCursor(GuiCursorHost *host, const char *text)
{
    ECBase::ECString local(text);
    host->cursor = local;
}

// FUNCTION: 0x0051C4B0
void GuiFSCommand::GetNum2DARows(GuiMovie *movie, const char *name)
{
    ECBase::ECString key(name);
    GdaStore *store = g_rules->gdaStore;
    int count = 0;
    C2DASource *table = store->FindTable(key.WideToLongSigned());
    if (table)
    {
        count = table->vf14();
    }
    movie->SetFSCommandReturnValue(GFxValue((Double)count));
}

// From src/GUI/0x0051C580_Gui_Get2DACellAsString.cpp
// Candidate for 0x0051C580 Gui_Get2DACellAsString.

// FUNCTION: 0x0051C580
void Gui_Get2DACellAsString(C2DASource *table, ECBase::ECString *out, int row, int column)
{
    int type = -1;
    table->GetCellTypeByIndices(row, column, &type);
    if (type == 1)
    {
        int v = 0;
        table->GetIntByIndices(row, column, &v);
        out->IntToWide(v);
        return;
    }
    if (type == 2)
    {
        float f = 0.0f;
        table->GetFloatByIndices(row, column, &f);
        out->FloatToWide(f);
        return;
    }
    if (type == 3)
    {
        unsigned char b = 0;
        table->GetBoolByIndices(row, column, &b);
        out->IntToWide(b != 0);
        return;
    }
    if (type == 0 || type == 4)
    {
        table->GetStringByIndices(row, column, out);
    }
}

// FUNCTION: 0x0051C660
void GuiExternal::SendTelemetryInfo(int unused, const GFxValue *args, int mode)
{
    if (mode == 3 && EclipseGame::Get() != 0)
    {
        unsigned int x;
        unsigned int y;
        unsigned int bufA;
        unsigned int bufB;
        const char *pa = args[0].GetString();
        strncpy((char *)&bufA, pa, 4);
        const char *pb = args[1].GetString();
        strncpy((char *)&bufB, pb, 4);
        x = bufA;
        y = bufB;
        Endian::SwapUInt32(&x);
        Endian::SwapUInt32(&y);
        const char *pc = args[2].GetString();
        ECBase::ECString s(pc);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(x, y, &s, 0);
    }
}

// FUNCTION: 0x0051C760
void GuiExternal::FilterKeyboardInput(int unused, const GFxValue *args, int argc)
{
    if (argc == 1)
    {
        if (EclipseGame::Get() != 0)
        {
            ECBase::ECString filter(args->GetString());
            g_scaleformManager->SetKeyboardFilter(filter);
        }
    }
}

// FUNCTION: 0x0051C800
void GuiExternal::SendMessage(GuiMovie *movie, const GFxValue *args, unsigned count)
{
    if (count > 0 && args->GetType() == GFxValue::VT_String)
    {
        SendMessageResult result = BuildSendMessage(args, count);
        if (result.receiver && result.message)
        {
            Messages::Send(result.message, result.receiver);
        }
    }
}

// From src/Messaging/0x0051C890_PlayMovieMessage_GetType.cpp
// FUNCTION: 0x0051C890
void *PlayMovieMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0051C8C0_PlayMovieMessage_Clone.cpp
// FUNCTION: 0x0051C8C0
void *PlayMovieMessage::Clone()
{
    return new PlayMovieMessage(*this);
}

// From src/Messaging/0x0051C930_PlayMovieMessage_InitType.cpp
// FUNCTION: 0x0051C930
void PlayMovieMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0051C950_PlayMovieMessage_GetName.cpp
// FUNCTION: 0x0051C950
void *PlayMovieMessage::GetName()
{
    static ECBase::ECString s_name(L"PlayMovieMessage");
    return &s_name;
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void PlayMovieMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&movieName);
}

// From src/Messaging/0x0051C9E0_StopMovieMessage_GetType.cpp
// FUNCTION: 0x0051C9E0
void *StopMovieMessage::GetType()
{
    if ((StopMovieMessage::GetType::s_guard & 1) == 0)
    {
        StopMovieMessage::GetType::s_guard = StopMovieMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0051CA10_StopMovieMessage_Clone.cpp
// FUNCTION: 0x0051CA10
void *StopMovieMessage::Clone()
{
    return new StopMovieMessage(*this);
}

// From src/Messaging/0x0051CA80_StopMovieMessage_InitType.cpp
// FUNCTION: 0x0051CA80
void StopMovieMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0051CAA0_StopMovieMessage_GetName.cpp
// FUNCTION: 0x0051CAA0
void *StopMovieMessage::GetName()
{
    static ECBase::ECString s_name(L"StopMovieMessage");
    return &s_name;
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void StopMovieMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&text);
}

// From src/Messaging/0x0051CB10_PushGUIScreenMessage_Clone.cpp
// FUNCTION: 0x0051CB10
void *PushGUIScreenMessage::Clone()
{
    return new PushGUIScreenMessage(*this);
}

// From src/Messaging/0x0051CB80_PushGUIScreenMessage_GetName.cpp
// FUNCTION: 0x0051CB80
void *PushGUIScreenMessage::GetName()
{
    static ECBase::ECString s_name(L"PushGUIScreenMessage");
    return &s_name;
}

// FUNCTION: 0x0051CBF0
void GuiFSCommand::StopMovie(const ECBase::ECString &fallback, const char *name)
{
    ECBase::ECString local(name);
    if (local.size() == 0)
    {
        local = fallback;
    }
    Messages::Post(new StopMovieMessage(local), g_scaleformManager);
}

// FUNCTION: 0x0051CCC0
void GuiFSCommand::AdvanceFrame(GuiMovie *movie)
{
    if (movie->manualFrameAdvanceCount < 2)
    {
        movie->GetMovieView()->Advance(0.0f, 0);
        movie->manualFrameAdvanceCount = movie->manualFrameAdvanceCount + 1;
    }
}

// From src/GUI/0x0051CD50_GuiExternal_AddTokenObserver.cpp
// FUNCTION: 0x0051CD50
void GuiExternal::AddTokenObserver(GuiMovie *movie, const GFxValue *args)
{
    ECBase::ECString label(args[0].GetString());
    ECBase::ECString extra(args[1].GetString());
    ECBase::ECString tokenPath(args[2].GetString());
    unsigned int id = movie->AddTokenObserver(&label, &tokenPath, &extra);
    movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue((double)id));
}

// FUNCTION: 0x0051CEA0
void GuiExternal::AddTokenObserverWithID(GuiMovie *movie, const GFxValue *args, unsigned argc)
{
    unsigned int id = (unsigned int)args[0].GetNumber();
    ECBase::ECString tokenPath(args[1].GetString());
    float delay = 0.0f;
    if (argc > 2)
    {
        delay = (float)args[2].GetNumber();
    }
    movie->AddTokenObserverWithID(id, &tokenPath, delay);
    movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue((double)id));
}

// FUNCTION: 0x0051CFD0
void GuiExternal::GetNumber(GuiMovie *movie, const GFxValue *args, int argc)
{
    if (argc == 1 && args->GetType() == GFxValue::VT_String)
    {
        SmartData::IAttribute *attr = FindAttribute(args->GetString());
        if (attr != 0 && attr != &SmartData::g_nullAttribute)
        {
            movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue(attr->GetNumber()));
        }
        else
        {
            GFxValue value(GFxValue::VT_Null);
            movie->GetMovieView()->SetExternalInterfaceRetVal(value);
        }
    }
    else
    {
        GFxValue value(GFxValue::VT_Null);
        movie->GetMovieView()->SetExternalInterfaceRetVal(value);
    }
}

// FUNCTION: 0x0051D130
void GuiExternal::AbilityExists(GuiMovie *movie, const GFxValue *args, unsigned count)
{
    bool found = false;
    if (count > 0)
    {
        found = GuiAbilityRecords::Find((unsigned int)args->GetNumber()) != 0;
    }
    SetReturnValue(movie, GFxValue((double)found));
}

// FUNCTION: 0x0051D300
void GuiFSCommand::PlaySound(int unused, const char *name)
{
    ECBase::ECString local(name);
    PlayEvent(local.c_str());
}

// FUNCTION: 0x0051D3B0
void GuiFSCommand::GetValue(GuiMovie *movie, const char *name)
{
    SmartData::IAttribute *attr = SmartData::TokenManager::Get()->Find(name, 0);
    if (attr != 0)
    {
        if (attr == &SmartData::g_nullAttribute)
        {
            movie->SetFSCommandReturnValue(GFxValue(GFxValue::VT_Null));
            return;
        }
        movie->SetFSCommandReturnValue(GFxValue(attr->GetText().c_str()));
    }
}

// FUNCTION: 0x0051D4B0
void GuiFSCommand::FormatFloat(GuiMovie *movie, const char *text)
{
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    ECBase::ECString first = str.CheckedSubstring(0, pos);
    ECBase::ECString rest = str.CheckedSubstring(pos + 1, 0xffffffff);
    ECBase::ECString result;
    DateTimeLocalization::FormatNumber(&rest, &result, first.WideToLong());
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// From src/GUI/0x0051F110_ReplaceDesignerTags.cpp
// CRules embeds an abbreviated C2DASource declaration.
extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

ECBase::ECString ExpandDesignerTag(const ECBase::ECString &tag);

__forceinline unsigned FindTagEnd(const ECBase::ECString *s, unsigned i)
{
    return s->find(L'>', i);
}

// FUNCTION: 0x0051D620
ECBase::ECString __cdecl ExpandDesignerTag(const ECBase::ECString &tag)
{
    Eclipse::GroupedInputMappings *input = Eclipse::GroupedInputMappings::Get();
    if (!g_clientExoApp->GetParty())
    {
        return tag;
    }

    bool swapMouse = g_ClientOptions->swapMouseButtons.Get();

    // CRC-32 of the UTF-16LE designer tag with brackets (e.g. L"<CameraLeft/>").
    enum DesignerTagHash
    {
        kTag_CameraLeft = 0x3099b859u,
        kTag_CameraRight = 0x4cc64741u,
        kTag_ZoomInMouse = 0x90d8965eu,
        kTag_ZoomOutMouse = 0x7df5ce9cu,
        kTag_MoveForwardKey = 0x1a7cdc63u,
        kTag_MoveBackwardKey = 0x573560afu,
        kTag_MoveRightKey = 0xd036f9cdu,
        kTag_MoveLeftKey = 0x81036069u,
        kTag_PauseKey = 0x592ce0fdu,
        kTag_CharacterRecordKey = 0xc94b01fdu,
        kTag_JournalKey = 0x2022a75bu,
        kTag_InventoryKey = 0x9cc1864eu,
        kTag_SkillsKey = 0xc17f2f43u,
        kTag_SpellsTalentsKey = 0xcb64b7e5u,
        kTag_AreaMapKey = 0xe20aece1u,
        kTag_MainMenuKey = 0xe3822346u,
        kTag_TacticsKey = 0xfe490e28u,
        kTag_PartySelectKey = 0xc98d7d59u,
        kTag_SelectChar1 = 0x1addb8d9u,
        kTag_SelectChar2 = 0x9c49ca77u,
        kTag_SelectChar3 = 0x571519d2u,
        kTag_SelectChar4 = 0x4a10296au,
        kTag_SwapWeaponsKey = 0x4e30bcd8u,
        kTag_RunWalkKey = 0x9520567du,
        kTag_HoldPositionsKey = 0xcf740346u,
        kTag_QuickSaveKey = 0xce4cb1b8u,
        kTag_QuickLoadKey = 0xaec865a0u,
        kTag_HighlightKey = 0x07cc5686u,
        kTag_ScreenshotKey = 0xdd2671d2u,
        kTag_RightClickDefault = 0x4fbe9dfdu,
        kTag_LeftClickDefault = 0x2270e9d4u,
        kTag_RightClickDefaultCapped = 0xad658054u,
        kTag_LeftClickDefaultCapped = 0xad5c18adu,
        kTag_RightClickingDefault = 0x1f929cedu,
        kTag_LeftClickingDefault = 0xe5fe4f5au,
        kTag_RightClickingDefaultCapped = 0x47c01040u,
        kTag_LeftClickingDefaultCapped = 0x1908836bu,
        kTag_RightButtonDefault = 0x625af2f8u,
        kTag_LeftButtonDefault = 0x7174b5f8u,
        kTag_FirstName = 0x7295cd60u,
        kTag_LastName = 0xcaad80adu,
        kTag_FullName = 0x8595d073u,
        kTag_DogName = 0x8473b14cu,
    };

    switch (const_cast<ECBase::ECString &>(tag).Crc32())
    {
    case kTag_CameraLeft:
        return *(ECBase::ECString *)input->GetKeyText(L"MoveCameraLeft");
    case kTag_CameraRight:
        return *(ECBase::ECString *)input->GetKeyText(L"MoveCameraRight");
    case kTag_ZoomInMouse:
        return *(ECBase::ECString *)input->GetKeyText(L"ZoomIn");
    case kTag_ZoomOutMouse:
        return *(ECBase::ECString *)input->GetKeyText(L"ZoomOut");
    case kTag_MoveForwardKey:
        return *(ECBase::ECString *)input->GetKeyText(L"RunCharacterForward");
    case kTag_MoveBackwardKey:
        return *(ECBase::ECString *)input->GetKeyText(L"RunCharacterBackward");
    case kTag_MoveRightKey:
        return *(ECBase::ECString *)input->GetKeyText(L"RunCharacterRight");
    case kTag_MoveLeftKey:
        return *(ECBase::ECString *)input->GetKeyText(L"RunCharacterLeft");
    case kTag_PauseKey:
        return *(ECBase::ECString *)input->GetKeyText(L"TogglePause");
    case kTag_CharacterRecordKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleCharacterRecord");
    case kTag_JournalKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleJournal");
    case kTag_InventoryKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleInventory");
    case kTag_SkillsKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleSkills");
    case kTag_SpellsTalentsKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleSpellsTalents");
    case kTag_AreaMapKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleMap");
    case kTag_MainMenuKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleMainMenu");
    case kTag_TacticsKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleTactics");
    case kTag_PartySelectKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleFullPartySelect");
    case kTag_SelectChar1:
        return *(ECBase::ECString *)input->GetKeyText(L"SelectPartyMember1");
    case kTag_SelectChar2:
        return *(ECBase::ECString *)input->GetKeyText(L"SelectPartyMember2");
    case kTag_SelectChar3:
        return *(ECBase::ECString *)input->GetKeyText(L"SelectPartyMember3");
    case kTag_SelectChar4:
        return *(ECBase::ECString *)input->GetKeyText(L"SelectPartyMember4");
    case kTag_SwapWeaponsKey:
        return *(ECBase::ECString *)input->GetKeyText(L"SwapWeaponSets");
    case kTag_RunWalkKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleRunWalk");
    case kTag_HoldPositionsKey:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleHoldParty");
    case kTag_QuickSaveKey:
        return *(ECBase::ECString *)input->GetKeyText(L"QuickSave");
    case kTag_QuickLoadKey:
        return *(ECBase::ECString *)input->GetKeyText(L"QuickLoad");
    case kTag_HighlightKey:
        return *(ECBase::ECString *)input->GetKeyText(L"HighlightObjects");
    case kTag_ScreenshotKey:
        return *(ECBase::ECString *)input->GetKeyText(L"Screenshot");
    case kTag_RightClickDefault:
        return *(swapMouse ? LocString(0x6171c) : LocString(0x6171b)).GetText();
    case kTag_LeftClickDefault:
        return *(swapMouse ? LocString(0x6171b) : LocString(0x6171c)).GetText();
    case kTag_RightClickDefaultCapped:
        return *(swapMouse ? LocString(0x50bd7) : LocString(0x50bd8)).GetText();
    case kTag_LeftClickDefaultCapped:
        return *(swapMouse ? LocString(0x50bd8) : LocString(0x50bd7)).GetText();
    case kTag_RightClickingDefault:
        return *(swapMouse ? LocString(0x6171e) : LocString(0x6171d)).GetText();
    case kTag_LeftClickingDefault:
        return *(swapMouse ? LocString(0x6171d) : LocString(0x6171e)).GetText();
    case kTag_RightClickingDefaultCapped:
        return *(swapMouse ? LocString(0x61720) : LocString(0x6171f)).GetText();
    case kTag_LeftClickingDefaultCapped:
        return *(swapMouse ? LocString(0x6171f) : LocString(0x61720)).GetText();
    case kTag_RightButtonDefault:
        return *(swapMouse ? LocString(0x61722) : LocString(0x61721)).GetText();
    case kTag_LeftButtonDefault:
        return *(swapMouse ? LocString(0x61721) : LocString(0x61722)).GetText();
    case kTag_FirstName:
        return *g_clientExoApp->GetParty()->GetFirstNameString();
    case kTag_LastName:
        return *g_clientExoApp->GetParty()->GetLastNameString();
    case kTag_FullName:
        return g_clientExoApp->GetParty()->GetFullNameString();
    case kTag_DogName:
        return *g_clientExoApp->GetParty()->GetDogNameString();
    default:
        return tag;
    }
}

// FUNCTION: 0x0051EA00
void GuiFSCommand::Get2DAHash(GuiMovie *movie, const char *name)
{
    ECBase::ECString key(name);
    unsigned crc = Hash(key.ToLowerAscii());
    movie->SetFSCommandReturnValue(GFxValue((Double)crc));
}

// FUNCTION: 0x0051EAE0
void GuiFSCommand::GetTlkString(GuiMovie *movie, const char *text)
{
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    int id = str.CheckedSubstring(0, pos).WideToLong();
    ECBase::ECString rest = str.CheckedSubstring(pos + 1, 0xffffffff);
    LocString loc(id);
    ECBase::ECString *t = loc.GetText();
    if (loc.EnsureResolved())
    {
        movie->SetFSCommandReturnValue(GFxValue(t->c_str()));
    }
    else
    {
        movie->SetFSCommandReturnValue(GFxValue(L""));
    }
}

// FUNCTION: 0x0051EC60
void GuiExternal::GetValue(GuiMovie *movie, const GFxValue *args, int mode)
{
    if (mode == 1 && args->GetType() == GFxValue::VT_String)
    {
        SmartData::IAttribute *attr = FindAttribute(args->GetString());
        if (attr != 0 && attr != &SmartData::g_nullAttribute)
        {
            movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue(attr->GetText().c_str()));
        }
        else
        {
            SetReturnValue(movie, GFxValue(GFxValue::VT_Null));
        }
    }
    else
    {
        SetReturnValue(movie, GFxValue(GFxValue::VT_Null));
    }
}

// FUNCTION: 0x0051EE00
void GuiExternal::GetString(GuiMovie *movie, const GFxValue *args, int mode)
{
    GetValue(movie, args, mode);
}

static __forceinline bool TrySetModuleName(GuiMovie *movie)
{
    if (g_clientExoApp && g_clientExoApp->GetModule())
    {
        SetReturnValue(movie, GFxValue(g_clientExoApp->GetModule()->ForScript_GetName().c_str()));
        return true;
    }
    return false;
}

// FUNCTION: 0x0051EE10
void GuiExternal::GetCurrentModuleName(GuiMovie *movie)
{
    if (!TrySetModuleName(movie))
        SetReturnValue(movie, GFxValue(GFxValue::VT_Null));
}

// FUNCTION: 0x0051EF50
void GuiExternal::GetMainModuleName(GuiMovie *movie, const GFxValue *args, unsigned int flag)
{
    ECBase::ECString name;
    if (flag > 0)
    {
        double d = args->GetNumber();
        if (d == 0.0)
        {
            name = *LocString(0x63788).GetText();
        }
        else
        {
            double e = args->GetNumber();
            if (e == 1.0)
            {
                AddInRecord *record = g_addInsManager.Find(L"DAO_PRC_EP_1");
                if (record != 0 && record->enabled)
                {
                    name = *static_cast<ECBase::ECString *>(record->GetLocalizedText());
                }
            }
        }
    }
    SetReturnValue(movie, GFxValue(name.c_str()));
}

// FUNCTION: 0x0051F110
void ReplaceDesignerTags(ECBase::ECString *param_1)
{
    ECBase::ECString *s = param_1;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(0x8f);
    if (table != 0)
    {
        ECBase::ECString a;
        ECBase::ECString b;
        int count = table->vf14();
        for (int i = 0; i < count; ++i)
        {
            table->GetStringByIndices(i, 1, &a);
            table->GetStringByIndices(i, 2, &b);
            s->ReplaceAll(&a, &b);
        }
    }
    unsigned i = 0;
    if (i < s->size())
    {
        do
        {
            const wchar_t *ch;
            if (i <= s->size())
            {
                ch = &(*s)[i];
            }
            else
            {
                _ReadWriteBarrier();
                unsigned end = s->size();
                ch = &(*s)[end];
            }
            if (*ch == L'<')
            {
                unsigned j = FindTagEnd(s, i);
                if (j == (unsigned)-1)
                    break;
                ECBase::ECString tag = s->CheckedSubstring(i, j - i + 1);
                s->replace(i, tag.size(), ExpandDesignerTag(tag));
            }
            ++i;
        } while (i < s->size());
    }
}

// FUNCTION: 0x0051F2F0
void GuiExternal::ReplaceDesignerTags(GuiMovie *movie, const GFxValue *args, unsigned argc)
{
    int length = GUTF8Util::GetLength(args->GetString());
    ECBase::ECString text;
    text.resize(length);
    const char *utf8 = args->GetString();
    wchar_t *buffer = const_cast<wchar_t *>(text.c_str());
    GUTF8Util::DecodeString(buffer, utf8);
    ::ReplaceDesignerTags(&text);
    movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue(text.c_str()));
}

// FUNCTION: 0x0051F410
void GuiFSCommand::ReplaceDesignerTags(GuiMovie *movie, const char *text)
{
    int n = GUTF8Util::GetLength(text, -1);
    ECBase::ECString s;
    s.resize(n);
    GUTF8Util::DecodeString((wchar_t *)s.c_str(), text, -1);
    ::ReplaceDesignerTags(&s);
    movie->SetFSCommandReturnValue(GFxValue(s.c_str()));
}

// The command table's lookup, emitted for DispatchFSCommand (DispatchExternalInterface's copy folds into it).
// FUNCTION: 0x0051F4F0 Map<unsigned int,void (__cdecl*)(void *,int)>::FindValue

// From src/GUI/0x0051F5F0_GuiCommands_DispatchFSCommand.cpp
// FUNCTION: 0x0051F5F0
void GuiCommands::DispatchFSCommand(void *id, char *name, int arg)
{
    unsigned int key = Crc32((const unsigned char *)name, strlen(name));
    FSCommandFn *slot = &fsCommands.FindValue(key);
    if (*slot != 0)
        (*slot)(id, arg);
}

// From src/GUI/0x0051F640_GuiCommands_DispatchExternalInterface.cpp
// FUNCTION: 0x0051F640
void GuiCommands::DispatchExternalInterface(int value, char *name, int a3, int a4)
{
    unsigned int key = Crc32((const unsigned char *)name, strlen(name));
    ExternalInterfaceFn *slot = &externalInterfaceCommands.FindValue(key);
    if (*slot != 0)
    {
        (*slot)(value, a3, a4);
    }
}

// FUNCTION: 0x0051F6E0
void GuiFSCommand::SetValueUnicode(int unused, const char *text)
{
    ECBase::PoolCharString s(text);
    unsigned sp = s.find(' ', 0);
    ECBase::PoolCharString name = s.substr(0, sp);
    ECBase::PoolCharString value = s.substr(sp + 1, 0xffffffff);
    int len = GUTF8Util::GetLength(value.c_str(), -1);
    ECBase::ECString wv;
    wv.resize(len);
    GUTF8Util::DecodeString((wchar_t *)wv.c_str(), value.c_str(), -1);
    SmartData::IAttribute *a = SmartData::TokenManager::Get()->Find(ECBase::ECString(name.c_str()), 0);
    if (a != 0 && a != &SmartData::g_nullAttribute)
    {
        a->SetFromText(&wv);
    }
}

// out of line in the exe (0x0053CC40), its body visible in this unit
template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x0051F910
template <> void ECBase::ECDynArray<ECBase::ECString>::RemoveRange(unsigned int index, unsigned int count)
{
    if (index < size())
    {
        if (index + count >= size())
            EraseGuiStrings(*this, begin() + index, end());
        else
            EraseGuiStrings(*this, begin() + index, begin() + index + count);
    }
}

// FUNCTION: 0x0051FA40
void GuiFSCommand::PopContext(int unused, const char *text)
{
    ECBase::ECString name(text);
    int index;
    {
        ECBase::ECString key(text);
        index = g_guiContextStack.IndexOf(key);
    }
    if (index >= 0)
    {
        g_guiContextStack.RemoveRange(index, g_guiContextStack.size() - index);
        if (g_guiContextStack.size() != 0)
        {
            char flag[4];
            *(int *)flag = 1;
            ECBase::ECString &top = g_guiContextStack.Back();
            ((InputModes *)InputModes::Get())->Activate((int *)flag, top);
        }
        else
        {
            char flag[4];
            *(int *)flag = 1;
            ((InputModes *)InputModes::Get())->Deactivate((int *)flag, name);
        }
    }
}

// From src/GUI/0x005201C0_GuiCommands_RegisterFSCommand.cpp
// FUNCTION: 0x005201C0
void GuiCommands::RegisterFSCommand(const ECBase::ECString &name, FSCommandFn handler)
{
    unsigned int key = HashName(name.ToNarrow(), name);
    fsCommands.entries[key] = handler;
}

// From src/GUI/0x00520280_GuiCommands_RegisterExternalInterface.cpp
// FUNCTION: 0x00520280
void GuiCommands::RegisterExternalInterface(const ECBase::ECString &name, ExternalInterfaceFn handler)
{
    unsigned int key = HashName(name.ToNarrow(), name);
    externalInterfaceCommands.entries[key] = handler;
}

// FUNCTION: 0x00520340
void GuiFSCommand::ListMemberNames(GuiMovie *movie, const char *name)
{
    ECBase::ECDynArray<ECBase::ECString> names(0);
    ECBase::ECDynArray<const wchar_t *> ptrs(0);
    ECBase::ECString key(name);
    if (key.size() == 0)
    {
        SmartData::TokenManager::Get()->ListRootMemberNames(names);
    }
    else
    {
        SmartData::IAttribute *p = SmartData::TokenManager::Get()->Find(key, 0);
        if (p != 0)
        {
            SmartData::MemberIterator it(p);
            if (it.IsValid())
            {
                do
                {
                    names.push_back(*(ECBase::ECString *)it.GetName());
                    it.MoveNext();
                } while (it.IsValid());
            }
        }
    }
    if (!names.empty())
    {
        ptrs.Resize(names.size());
        for (unsigned i = 0; i < names.size(); ++i)
        {
            ptrs[i] = names[i].c_str();
        }
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_StringW, GuiMovie::s_fscRetvalPath, 0, ptrs.GetData(),
                                                ptrs.size(), GFxMovie::SV_Sticky);
    }
}

// FUNCTION: 0x005205A0
void GuiFSCommand::PushContext(int unused, const char *text)
{
    ECBase::ECString name(text);
    {
        ECBase::ECString entry(text);
        g_guiContextStack.push_back(entry);
    }
    char flag[4];
    *(int *)flag = 1;
    ((InputModes *)InputModes::Get())->Activate((int *)flag, name);
}

// FUNCTION: 0x005206A0
int Input::InputNameTable::GetId(const ECBase::ECString &name)
{
    if (map.map.find(name) == map.map.end())
        return 0;
    return (int)map.map[name];
}

// From src/GUI/0x00520700_GuiCommands_GuiCommands.cpp
// FUNCTION: 0x00520700
GuiCommands::~GuiCommands()
{
}

// FUNCTION: 0x005207A0
void GuiFSCommand::RemoveTokenObserverByID(GuiMovie *movie, const char *name)
{
    unsigned int id;
    WideStringStream ss;
    ss << name;
    id = 0;
    ss.stream >> id;
    movie->RemoveTokenObserverByID(id);
}

// FUNCTION: 0x00520870
void GuiFSCommand::GetM2DAValueByIndex(GuiMovie *movie, const char *text)
{
    WideStringStream ss;
    unsigned int col;
    int parsedTable;
    int rowIndex;
    {
        int tableId;
        int row;
        ss << text;
        tableId = 0;
        ss.stream >> tableId;
        row = 0;
        ss.stream >> row;
        col = 0;
        ss.stream >> col;
        parsedTable = tableId;
        rowIndex = row;
    }
    ECBase::ECString s;
    GFxValue ret(GFxValue::VT_Null);
    GdaStore *store = g_rules->gdaStore;
    C2DASource *src = store->FindTable(parsedTable);
    if (src != 0)
    {
        int cellType = -1;
        src->GetCellTypeByIndices(rowIndex, col, &cellType);
        if (cellType == 1)
        {
            int value = 0;
            src->GetIntByIndices(rowIndex, col, &value);
            ret.SetNumber((double)value);
        }
        else if (cellType == 2)
        {
            float value = 0.0f;
            src->GetFloatByIndices(rowIndex, col, &value);
            ret.SetNumber((double)value);
        }
        else if (cellType == 3)
        {
            bool b = false;
            src->GetBoolByIndices(rowIndex, col, (unsigned char *)&b);
            ret.SetBoolean(b);
        }
        else if (cellType == 0 || cellType == 4)
        {
            src->GetStringByIndices(rowIndex, col, &s);
            ret.SetStringW(s.c_str());
        }
    }
    movie->SetFSCommandReturnValue(ret);
}

// FUNCTION: 0x00520AD0
void GuiFSCommand::GetM2DAValue(GuiMovie *movie, const char *text)
{
    WideStringStream ss;
    unsigned int col;
    int parsedTable;
    int rowId;
    {
        int tableId;
        int row;
        ss << text;
        tableId = 0;
        ss.stream >> tableId;
        row = 0;
        ss.stream >> row;
        col = 0;
        ss.stream >> col;
        parsedTable = tableId;
        rowId = row;
    }
    ECBase::ECString s;
    GFxValue ret(GFxValue::VT_Null);
    GdaStore *store = g_rules->gdaStore;
    C2DASource *src = store->FindTable(parsedTable);
    if (src != 0)
    {
        int cellType = -1;
        src->GetCellTypeByRowId(rowId, col, &cellType);
        if (cellType == 1)
        {
            int value = 0;
            src->GetIntByRowId(rowId, col, &value);
            ret.SetNumber((double)value);
        }
        else if (cellType == 2)
        {
            float value = 0.0f;
            src->GetFloatByRowId(rowId, col, &value);
            ret.SetNumber((double)value);
        }
        else if (cellType == 3)
        {
            bool b = false;
            src->GetBoolByRowId(rowId, col, (unsigned char *)&b);
            ret.SetBoolean(b);
        }
        else if (cellType == 0 || cellType == 4)
        {
            src->GetStringByRowId(rowId, col, &s);
            ret.SetStringW(s.c_str());
        }
    }
    movie->SetFSCommandReturnValue(ret);
}

// FUNCTION: 0x00520D30
void GuiFSCommand::Get2DAValue(GuiMovie *movie, const char *text)
{
    WideStringStream stream;
    stream << text;
    int inputTable;
    {
        int tableId = 0;
        stream.stream >> tableId;
        inputTable = tableId;
    }
    int inputRow;
    {
        union {
            int rowId;
        } value;
        value.rowId = 0;
        stream.stream >> value.rowId;
        inputRow = value.rowId;
    }
    int col = 0;
    stream.stream >> (unsigned int &)col;
    ECBase::ECString result;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(inputTable);
    if (table != 0)
    {
        const int rowId = inputRow;
        int type = -1;
        table->GetCellTypeByRowId(rowId, col, &type);
        if (type == 1)
        {
            int intVal = 0;
            table->GetIntByRowId(rowId, col, &intVal);
            result.IntToWide(intVal);
        }
        else if (type == 2)
        {
            float f = 0.0f;
            table->GetFloatByRowId(rowId, col, &f);
            result.FloatToWide(f);
        }
        else if (type == 3)
        {
            unsigned char b = 0;
            table->GetBoolByRowId(rowId, col, &b);
            result.IntToWide(b ? 1 : 0);
        }
        else if (type == 0 || type == 4)
        {
            table->GetStringByRowId(rowId, col, &result);
        }
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// FUNCTION: 0x00520F80
void GuiFSCommand::Get2DAValueByRowIndexColumnHash(GuiMovie *movie, const char *name)
{
    WideStringStream ss;
    ss << name;
    int tableId = 0;
    ss.stream >> tableId;
    int row = 0;
    ss.stream >> row;
    unsigned int columnHash = 0;
    ss.stream >> columnHash;
    ECBase::ECString result;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *src = store->FindTable(tableId);
    if (src != 0)
    {
        int column = src->FindColumn(columnHash);
        if (column != -1)
        {
            Gui_Get2DACellAsString(src, &result, row, column);
        }
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// FUNCTION: 0x00521120
void GuiFSCommand::Get2DAValueByRowIndexColumnName(GuiMovie *movie, const char *name)
{
    WideStringStream ss;
    ss << name;
    int tableId = 0;
    ss.stream >> tableId;
    int row = 0;
    ss.stream >> row;
    ECBase::ECString column;
    column.ReadFrom(ss.stream);
    ECBase::ECString result;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *src = store->FindTable(tableId);
    if (src != 0)
    {
        unsigned int crc = Hash(column.ToLowerAscii());
        int col = src->FindColumn(crc);
        if (col != -1)
            Gui_Get2DACellAsString(src, &result, row, col);
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// FUNCTION: 0x00521320
void GuiFSCommand::Get2DAValueByColumnName(GuiMovie *movie, const char *text)
{
    WideStringStream stream;
    stream << text;
    int inputTable;
    {
        int tableId = 0;
        stream.stream >> tableId;
        inputTable = tableId;
    }
    int inputRow;
    {
        union {
            int rowId;
        } value;
        value.rowId = 0;
        stream.stream >> value.rowId;
        inputRow = value.rowId;
    }
    ECBase::ECString key;
    key.ReadFrom(stream.stream);
    unsigned col = HashLower(key.ToLowerAscii());
    ECBase::ECString result;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(inputTable);
    if (table != 0)
    {
        const int rowId = inputRow;
        int type = -1;
        table->GetCellTypeByRowId(rowId, col, &type);
        if (type == 1)
        {
            int intVal = 0;
            table->GetIntByRowId(rowId, col, &intVal);
            result.IntToWide(intVal);
        }
        else if (type == 2)
        {
            float f = 0.0f;
            table->GetFloatByRowId(rowId, col, &f);
            result.FloatToWide(f);
        }
        else if (type == 3)
        {
            unsigned char b = 0;
            table->GetBoolByRowId(rowId, col, &b);
            result.IntToWide(b ? 1 : 0);
        }
        else if (type == 0 || type == 4)
        {
            table->GetStringByRowId(rowId, col, &result);
        }
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// FUNCTION: 0x005215D0
void GuiFSCommand::Get2DAValueByIndex(GuiMovie *movie, const char *name)
{
    WideStringStream ss;
    ss << name;
    int tableId = 0;
    ss.stream >> tableId;
    int row = 0;
    ss.stream >> row;
    unsigned int columnHash = 0;
    ss.stream >> columnHash;
    ECBase::ECString result;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *src = store->FindTable(tableId);
    if (src != 0)
    {
        Gui_Get2DACellAsString(src, &result, row, columnHash);
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// FUNCTION: 0x00521760
Input::InputNameTable::InputNameTable() : Online::TextTable(ECBase::ECString()), map(0)
{
}

// FUNCTION: 0x005217D0
Input::InputNameTable *Input::InputNameTable::Get()
{
    static InputNameTable s_instance;
    return &s_instance;
}

// the exe folds this body with InputNames::~InputNames (0x008822F0)
Input::InputNameTable::~InputNameTable()
{
}

// FUNCTION: 0x00521840
void GuiFSCommand::EnableGameState(int unused, const char *text)
{
    ECBase::ECString name(text);
    unsigned idx = name.find(L' ', 0);
    ECBase::ECString group = name.CheckedSubstring(0, idx);
    ECBase::ECString action = name.CheckedSubstring(idx + 1, 0xffffffff);
    unsigned int id = Input::InputNameTable::Get()->GetId(action);
    ((InputModes *)InputModes::Get())->Group(group).AllowInput(id);
}

// FUNCTION: 0x00521940
void GuiFSCommand::BlockGameState(int unused, const char *text)
{
    ECBase::ECString local64(text);
    unsigned pos = local64.find(L' ', 0);
    ECBase::ECString local2c = local64.CheckedSubstring(0, pos);
    ECBase::ECString local48 = local64.CheckedSubstring(pos + 1, 0xffffffff);
    unsigned input = Input::InputNameTable::Get()->GetId(local48);
    ((InputModes *)InputModes::Get())->Group(local2c).BarInput(input);
}

// FUNCTION: 0x00521A40
void GuiFSCommand::GetGameStateValue_Float(GuiMovie *movie, const char *name)
{
    int id = Input::InputNameTable::Get()->GetId(name);
    float f = Input::Get()->FloatValue(&id);
    movie->SetFSCommandReturnValue(GFxValue((Double)f));
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void PushGUIScreenMessage::vf20(int, int, int, int)
{
}

void PushGUIScreenMessage::vf1C(int, int)
{
}

void PushGUIScreenMessage::vf24(int, int)
{
}

void PushGUIScreenMessage::vf28(int)
{
}

// From src/GUI/0x00521AF0_GuiCommands_GuiCommands.cpp
// FUNCTION: 0x00521AF0
GuiCommands::GuiCommands()
{
    RegisterFSCommand(L"Warning", (FSCommandFn)GuiFSCommand::Warning);
    RegisterFSCommand(L"AddTokenObserver", (FSCommandFn)GuiFSCommand::AddTokenObserver);
    RegisterFSCommand(L"RemoveTokenObserver", (FSCommandFn)GuiFSCommand::RemoveTokenObserver);
    RegisterFSCommand(L"RemoveTokenObserverByID", (FSCommandFn)GuiFSCommand::RemoveTokenObserverByID);
    RegisterFSCommand(L"SendMessage", (FSCommandFn)GuiFSCommand::SendMessage);
    RegisterFSCommand(L"PostMessage", (FSCommandFn)GuiFSCommand::PostMessage);
    RegisterFSCommand(L"LoadMovie", (FSCommandFn)GuiFSCommand::LoadMovie);
    RegisterFSCommand(L"PlayMovie", (FSCommandFn)GuiFSCommand::PlayMovie);
    RegisterFSCommand(L"StopMovie", (FSCommandFn)GuiFSCommand::StopMovie);
    RegisterFSCommand(L"HideGuiScene", (FSCommandFn)GuiFSCommand::HideGuiScene);
    RegisterFSCommand(L"LoadModule", (FSCommandFn)GuiFSCommand::LoadModule);
    RegisterFSCommand(L"QuitGame", (FSCommandFn)GuiFSCommand::QuitGame);
    RegisterFSCommand(L"PlaySound", (FSCommandFn)GuiFSCommand::PlaySound);
    RegisterFSCommand(L"GetValue", (FSCommandFn)GuiFSCommand::GetValue);
    RegisterFSCommand(L"SetValue", (FSCommandFn)GuiFSCommand::SetValue);
    RegisterFSCommand(L"SetValueUnicode", (FSCommandFn)GuiFSCommand::SetValueUnicode);
    RegisterFSCommand(L"GetNumMembers", (FSCommandFn)GuiFSCommand::GetNumMembers);
    RegisterFSCommand(L"ListMemberNames", (FSCommandFn)GuiFSCommand::ListMemberNames);
    RegisterFSCommand(L"SetTimeScale", (FSCommandFn)GuiFSCommand::SetTimeScale);
    RegisterFSCommand(L"ReplaceDesignerTags", (FSCommandFn)GuiFSCommand::ReplaceDesignerTags);
    RegisterFSCommand(L"Get2DAHash", (FSCommandFn)GuiFSCommand::Get2DAHash);
    RegisterFSCommand(L"GetNum2DARows", (FSCommandFn)GuiFSCommand::GetNum2DARows);
    RegisterFSCommand(L"Get2DAValue", (FSCommandFn)GuiFSCommand::Get2DAValue);
    RegisterFSCommand(L"Get2DAValueByColumnName", (FSCommandFn)GuiFSCommand::Get2DAValueByColumnName);
    RegisterFSCommand(L"Get2DAValueByIndex", (FSCommandFn)GuiFSCommand::Get2DAValueByIndex);
    RegisterFSCommand(L"Get2DAValueByRowIndexColumnHash", (FSCommandFn)GuiFSCommand::Get2DAValueByRowIndexColumnHash);
    RegisterFSCommand(L"Get2DAValueByRowIndexColumnName", (FSCommandFn)GuiFSCommand::Get2DAValueByRowIndexColumnName);
    RegisterFSCommand(L"GetNumM2DARows", (FSCommandFn)GuiFSCommand::GetNum2DARows);
    RegisterFSCommand(L"GetM2DAValue", (FSCommandFn)GuiFSCommand::GetM2DAValue);
    RegisterFSCommand(L"GetM2DAValueByIndex", (FSCommandFn)GuiFSCommand::GetM2DAValueByIndex);
    RegisterFSCommand(L"GetTlkString", (FSCommandFn)GuiFSCommand::GetTlkString);
    RegisterFSCommand(L"PlayGUISound", (FSCommandFn)GuiFSCommand::PlayGUISound);
    RegisterFSCommand(L"StopGUISound", (FSCommandFn)GuiFSCommand::StopGUISound);
    RegisterFSCommand(L"AdvanceFrame", (FSCommandFn)GuiFSCommand::AdvanceFrame);
    RegisterFSCommand(L"CreateContext", (FSCommandFn)GuiFSCommand::CreateContext);
    RegisterFSCommand(L"PushContext", (FSCommandFn)GuiFSCommand::PushContext);
    RegisterFSCommand(L"PopContext", (FSCommandFn)GuiFSCommand::PopContext);
    RegisterFSCommand(L"ActivateContext", (FSCommandFn)GuiFSCommand::ActivateContext);
    RegisterFSCommand(L"DeactivateContext", (FSCommandFn)GuiFSCommand::DeactivateContext);
    RegisterFSCommand(L"EnableGameState", (FSCommandFn)GuiFSCommand::EnableGameState);
    RegisterFSCommand(L"BlockGameState", (FSCommandFn)GuiFSCommand::BlockGameState);
    RegisterFSCommand(L"BlockGameStatesByDefault", (FSCommandFn)GuiFSCommand::BlockGameStatesByDefault);
    RegisterFSCommand(L"EnableGameMessage", (FSCommandFn)GuiFSCommand::EnableGameMessage);
    RegisterFSCommand(L"BlockGameMessage", (FSCommandFn)GuiFSCommand::BlockGameMessage);
    RegisterFSCommand(L"BlockGameMessagesByDefault", (FSCommandFn)GuiFSCommand::BlockGameMessagesByDefault);
    RegisterFSCommand(L"GetGameStateValue_Bool", (FSCommandFn)GetGameStateValue_NoOp);
    RegisterFSCommand(L"GetGameStateValue_Int", (FSCommandFn)GetGameStateValue_NoOp);
    RegisterFSCommand(L"GetGameStateValue_Float", (FSCommandFn)GuiFSCommand::GetGameStateValue_Float);
    RegisterFSCommand(L"GetGameStateValue_Point", (FSCommandFn)GetGameStateValue_NoOp);
    RegisterFSCommand(L"FormatFloat", (FSCommandFn)GuiFSCommand::FormatFloat);
    RegisterFSCommand(L"SetCursor", (FSCommandFn)GuiFSCommand::SetCursor);
    RegisterExternalInterface(L"AddTokenObserver", (ExternalInterfaceFn)GuiExternal::AddTokenObserver);
    RegisterExternalInterface(L"AddTokenObserverWithID", (ExternalInterfaceFn)GuiExternal::AddTokenObserverWithID);
    RegisterExternalInterface(L"GetValue", (ExternalInterfaceFn)GuiExternal::GetValue);
    RegisterExternalInterface(L"GetNumber", (ExternalInterfaceFn)GuiExternal::GetNumber);
    RegisterExternalInterface(L"GetString", (ExternalInterfaceFn)GuiExternal::GetString);
    RegisterExternalInterface(L"ReplaceDesignerTags", (ExternalInterfaceFn)GuiExternal::ReplaceDesignerTags);
    RegisterExternalInterface(L"SendTelemetryInfo", (ExternalInterfaceFn)GuiExternal::SendTelemetryInfo);
    RegisterExternalInterface(L"SendMessage", (ExternalInterfaceFn)GuiExternal::SendMessage);
    RegisterExternalInterface(L"FilterKeyboardInput", (ExternalInterfaceFn)GuiExternal::FilterKeyboardInput);
    RegisterExternalInterface(L"GetCurrentModuleName", (ExternalInterfaceFn)GuiExternal::GetCurrentModuleName);
    RegisterExternalInterface(L"GetMainModuleName", (ExternalInterfaceFn)GuiExternal::GetMainModuleName);
    RegisterExternalInterface(L"AbilityExists", (ExternalInterfaceFn)GuiExternal::AbilityExists);
}

MapWithDescriptor DAT_00c314a4((LocString()));
MapWithDescriptor DAT_00c314dc((LocString()));
MapWithDescriptor DAT_00c31514((LocString()));
MapWithDescriptor DAT_00c3154c((LocString()));
ECBase::ECString DAT_00c31584(L"paperdoll");
ECBase::ECString DAT_00c315a0(L"player");
ECBase::ECString DAT_00c315cc;

// FUNCTION: 0x00ACF3B0 `dynamic initializer for 'DAT_00c314a4''
// FUNCTION: 0x00ACF3E0 `dynamic initializer for 'DAT_00c314dc''
// FUNCTION: 0x00ACF410 `dynamic initializer for 'DAT_00c31514''
// FUNCTION: 0x00ACF440 `dynamic initializer for 'DAT_00c3154c''
// FUNCTION: 0x00AD5C50 `dynamic atexit destructor for 'DAT_00c314a4''
// FUNCTION: 0x00AD5C60 `dynamic atexit destructor for 'DAT_00c314dc''
// FUNCTION: 0x00AD5C70 `dynamic atexit destructor for 'DAT_00c31514''
// FUNCTION: 0x00AD5C80 `dynamic atexit destructor for 'DAT_00c3154c''
// FUNCTION: 0x00ACF470 `dynamic initializer for 'DAT_00c31584''
// FUNCTION: 0x00AD5C10 `dynamic atexit destructor for 'DAT_00c31584''
// FUNCTION: 0x00ACF490 `dynamic initializer for 'DAT_00c315a0''
// FUNCTION: 0x00AD5C20 `dynamic atexit destructor for 'DAT_00c315a0''
// FUNCTION: 0x00ACF4B0 `dynamic initializer for 'g_guiContextStack''
// FUNCTION: 0x00AD5C40 `dynamic atexit destructor for 'g_guiContextStack''
// FUNCTION: 0x00ACF4D0 `dynamic initializer for 'DAT_00c315cc''
// FUNCTION: 0x00AD5C30 `dynamic atexit destructor for 'DAT_00c315cc''

// FUNCTION: 0x0051F550 ECBase::ECDynArray<ECBase::ECString>::IndexOf

// FUNCTION: 0x004F6EB0 WStringMap<void *>::WStringMap<void *>
