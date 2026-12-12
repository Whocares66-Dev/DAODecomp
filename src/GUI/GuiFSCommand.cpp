// The original translation unit of the object 0x0051B000..0x005229C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "GuiFSCommand.h"
#include "GuiCommands.h"
#include "GuiExternal.h"

#include "CClientExoApp.h"
#include "CCModule.h"
#include "DateTimeLocalization.h"
#include "Eclipse/GroupedInputMappings.h"
#include "EclipseGame.h"
#include "Endian.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIManager.h"
#include "GUI/ScaleformManager.h"
#include "GuiAbilityRecords.h"
#include "GuiMovie.h"
#include "Input/InputNameTable.h"
#include "InputModes.h"
#include "MapWithDescriptor.h"
#include "Math/Vector3f.h"
#include "MessageRegistry.h"
#include "Messages/DataStream.h"
#include "OnlineFeatures.h"
#include "PlayMovieMessage.h"
#include "PushGUIScreenMessage.h"
#include "SmartData/MemberIterator.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenManager.h"
#include "StopMovieMessage.h"
#include "WideStringStream.h"

Messages::ClassInfo PushGUIScreenMessage::s_classInfo = {-1, 0};

MapWithDescriptor DAT_00c314a4((LocString()));
MapWithDescriptor DAT_00c314dc((LocString()));
MapWithDescriptor DAT_00c31514((LocString()));
MapWithDescriptor DAT_00c3154c((LocString()));
ECBase::ECString DAT_00c31584(L"paperdoll");
ECBase::ECString DAT_00c315a0(L"player");
ECBase::ECDynArray<ECBase::ECString> g_guiContextStack(0);
ECBase::ECString DAT_00c315cc;

// <windows.h> names these as macros; the class methods keep their own names
#undef SendMessage
#undef PostMessage

extern CRules *g_rules;
extern GUI::ScaleformManager *g_scaleformManager;
extern CClientOptions *g_ClientOptions;
extern AddInsManager g_addInsManager;

// SetValueUnicode calls the shared string resize at 0x0051F7E2 (0x004C3F90).
extern template void ECBase::PoolString::resize(ECBase::PoolString::size_type);

// out of line in the exe (0x0051D2C0; ListMemberNames)
template __declspec(noinline) bool std::vector<ECBase::ECString>::empty() const;

// the column name's hash, inline: Crc32Wide over the lowered copy's characters
inline unsigned int Hash(const ECBase::ECString &s)
{
    return Crc32Wide(s.c_str(), s.size());
}

inline void PlayEvent(const ECBase::ECString &eventName)
{
    GUI::GUIManager::Get()->PlaySound(&eventName);
}

static __forceinline SmartData::IAttribute *FindAttribute(const char *name)
{
    return SmartData::TokenManager::Get()->Find(name, 0);
}

static __forceinline void SetReturnValue(GuiMovie *movie, const GFxValue &value)
{
    movie->GetMovieView()->SetExternalInterfaceRetVal(value);
}

// the CRC of the narrowed name over the wide name's length: the narrow copy is
// made before the length is read
static inline unsigned int HashName(const ECBase::PoolCharString &narrow, const ECBase::ECString &name)
{
    unsigned int length = name.length();
    return Crc32((const unsigned char *)narrow.c_str(), length);
}

// LoadModule builds a temporary ECString for the add-in check.
inline bool LoadModule_IsAddInEnabled(const ECBase::ECString &name)
{
    return g_addInsManager.IsEnabled(&name);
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

static void __cdecl GetGameStateValue_NoOp(GuiMovie *, const char *)
{
}

// FUNCTION: 0x004F6EB0 WStringMap<unsigned int>::WStringMap<unsigned int>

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
Messages::ClassInfo *PushGUIScreenMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0051B2A0_PushGUIScreenMessage_InitType.cpp
// FUNCTION: 0x0051B2A0
void PushGUIScreenMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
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
void GuiFSCommand::Warning(GuiMovie *, const char *text)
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
void GuiFSCommand::SendMessage(GuiMovie *, const char *text)
{
    Messages::PostedMessage m = Messages::FromCallbackText(text);
    if (m.receiver && m.message)
        Messages::Send(m.message, m.receiver);
}

// FUNCTION: 0x0051B680
void GuiFSCommand::PostMessage(GuiMovie *, const char *text)
{
    Messages::PostedMessage m = Messages::FromCallbackText(text);
    MessageRegistry::Get()->Post(m);
}

// FUNCTION: 0x0051B720
void GuiFSCommand::LoadMovie(GuiMovie *, const char *name)
{
    g_scaleformManager->PreloadMovieDef(name);
}

// FUNCTION: 0x0051B790
void GuiFSCommand::PlayMovie(GuiMovie *, const char *name)
{
    Messages::Post(new PlayMovieMessage(name), g_scaleformManager);
}

// FUNCTION: 0x0051B840
void GuiFSCommand::HideGuiScene(GuiMovie *, const char *name)
{
    ECBase::ECString label(name);
    g_clientExoApp->GetGUISystem()->CloseScreen(label);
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
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'MCOP', text, false);
        }
    }
    g_clientExoApp->LoadModule(text, 0);
}

// FUNCTION: 0x0051BB50
void GuiFSCommand::QuitGame(GuiMovie *, const char *)
{
    GetEclipseGame()->Shutdown();
}

// FUNCTION: 0x0051BB60
void GuiFSCommand::PlayGUISound(GuiMovie *, const char *text)
{
    ECBase::ECString full(text);
    unsigned pos = full.find(L' ', 0);
    ECBase::ECString name = full.CheckedSubstring(0, pos);
    int row = name.WideToLongSigned();
    ECBase::ECString column = full.CheckedSubstring(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->PlayGUISound(row, column);
}

// FUNCTION: 0x0051BC50
void GuiFSCommand::StopGUISound(GuiMovie *, const char *text)
{
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    ECBase::ECString first = str.CheckedSubstring(0, pos);
    int row = first.WideToLongSigned();
    ECBase::ECString column = str.CheckedSubstring(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->StopGUISound(row, column);
}

// FUNCTION: 0x0051BD40
void GuiFSCommand::SetValue(GuiMovie *, const char *text)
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
void GuiFSCommand::CreateContext(GuiMovie *, const char *text)
{
    ECBase::ECString name(text);
    InputModes::Get()->DefineGroup(name);
}

// FUNCTION: 0x0051C000
void GuiFSCommand::ActivateContext(GuiMovie *, const char *text)
{
    ECBase::ECString name(text);
    InputModes::Get()->Push(&name);
}

// FUNCTION: 0x0051C090
void GuiFSCommand::DeactivateContext(GuiMovie *, const char *name)
{
    ECBase::ECString local(name);
    InputModes::Get()->Pop(local);
}

// FUNCTION: 0x0051C120
void GuiFSCommand::BlockGameStatesByDefault(GuiMovie *, const char *text)
{
    ECBase::ECString local(text);
    // Group's argument is pushed before Get is called: the call's arguments come
    // before its object.
    InputModes::Get()->Group(local).barUnlistedInputs = 1;
}

// FUNCTION: 0x0051C1B0
void GuiFSCommand::EnableGameMessage(GuiMovie *, const char *text)
{
    ECBase::ECString full(text);
    unsigned sp = full.find(L' ', 0);
    ECBase::ECString a = full.CheckedSubstring(0, sp);
    ECBase::ECString b = full.CheckedSubstring(sp + 1, -1);
    InputModes::Get()->Group(a).Allow(b);
}

// FUNCTION: 0x0051C2A0
void GuiFSCommand::BlockGameMessage(GuiMovie *, const char *text)
{
    ECBase::ECString full(text);
    unsigned pos = full.find(L' ', 0);
    ECBase::ECString first = full.CheckedSubstring(0, pos);
    ECBase::ECString second = full.CheckedSubstring(pos + 1, 0xffffffff);
    InputModes::Get()->Group(first).Bar(second);
}

// FUNCTION: 0x0051C390
void GuiFSCommand::BlockGameMessagesByDefault(GuiMovie *, const char *text)
{
    ECBase::ECString local(text);
    InputModes::Get()->Group(local).barUnlistedText = true;
}

// FUNCTION: 0x0051C420
void GuiFSCommand::SetCursor(GuiMovie *host, const char *text)
{
    ECBase::ECString local(text);
    host->cursorName = local;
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
void GuiExternal::SendTelemetryInfo(GuiMovie *, const GFxValue *args, unsigned int mode)
{
    if (mode == 3 && EclipseGame::Get() != 0)
    {
        unsigned int x;
        unsigned int y;
        char bufA[sizeof(x)];
        char bufB[sizeof(y)];
        const char *pa = args[0].GetString();
        strncpy(bufA, pa, sizeof(bufA));
        const char *pb = args[1].GetString();
        strncpy(bufB, pb, sizeof(bufB));
        memcpy(&x, bufA, sizeof(x));
        memcpy(&y, bufB, sizeof(y));
        Endian::SwapUInt32(&x);
        Endian::SwapUInt32(&y);
        const char *pc = args[2].GetString();
        ECBase::ECString s(pc);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(x, y, s, 0);
    }
}

// FUNCTION: 0x0051C760
void GuiExternal::FilterKeyboardInput(GuiMovie *, const GFxValue *args, unsigned int argc)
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
Messages::ClassInfo *PlayMovieMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0051C8C0_PlayMovieMessage_Clone.cpp
// FUNCTION: 0x0051C8C0
Messages::Message *PlayMovieMessage::Clone()
{
    return new PlayMovieMessage(*this);
}

// From src/Messaging/0x0051C930_PlayMovieMessage_InitType.cpp
// FUNCTION: 0x0051C930
void PlayMovieMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0051C950_PlayMovieMessage_GetName.cpp
// FUNCTION: 0x0051C950
ECBase::ECString *PlayMovieMessage::GetName()
{
    static ECBase::ECString s_name(L"PlayMovieMessage");
    return &s_name;
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void PlayMovieMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&movieName);
}

// From src/Messaging/0x0051C9E0_StopMovieMessage_GetType.cpp
// FUNCTION: 0x0051C9E0
Messages::ClassInfo *StopMovieMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0051CA10_StopMovieMessage_Clone.cpp
// FUNCTION: 0x0051CA10
Messages::Message *StopMovieMessage::Clone()
{
    return new StopMovieMessage(*this);
}

// From src/Messaging/0x0051CA80_StopMovieMessage_InitType.cpp
// FUNCTION: 0x0051CA80
void StopMovieMessage::InitType()
{
    StaticClassInfo();
}

// From src/Messaging/0x0051CAA0_StopMovieMessage_GetName.cpp
// FUNCTION: 0x0051CAA0
ECBase::ECString *StopMovieMessage::GetName()
{
    static ECBase::ECString s_name(L"StopMovieMessage");
    return &s_name;
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void StopMovieMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&text);
}

// From src/Messaging/0x0051CB10_PushGUIScreenMessage_Clone.cpp
// FUNCTION: 0x0051CB10
Messages::Message *PushGUIScreenMessage::Clone()
{
    return new PushGUIScreenMessage(*this);
}

// From src/Messaging/0x0051CB80_PushGUIScreenMessage_GetName.cpp
// FUNCTION: 0x0051CB80
ECBase::ECString *PushGUIScreenMessage::GetName()
{
    static ECBase::ECString s_name(L"PushGUIScreenMessage");
    return &s_name;
}

// FUNCTION: 0x0051CBF0
void GuiFSCommand::StopMovie(GuiMovie *movie, const char *name)
{
    ECBase::ECString local(name);
    if (local.size() == 0)
    {
        local = movie->name;
    }
    Messages::Post(new StopMovieMessage(local), g_scaleformManager);
}

// FUNCTION: 0x0051CCC0
void GuiFSCommand::AdvanceFrame(GuiMovie *movie, const char *)
{
    if (movie->manualFrameAdvanceCount < 2)
    {
        movie->GetMovieView()->Advance(0.0f, 0);
        movie->manualFrameAdvanceCount = movie->manualFrameAdvanceCount + 1;
    }
}

// From src/GUI/0x0051CD50_GuiExternal_AddTokenObserver.cpp
// FUNCTION: 0x0051CD50
void GuiExternal::AddTokenObserver(GuiMovie *movie, const GFxValue *args, unsigned int)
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
void GuiExternal::GetNumber(GuiMovie *movie, const GFxValue *args, unsigned int argc)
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

// FUNCTION: 0x0051D200 std::basic_string<char,std::char_traits<char>,ECMemory::StringAllocator<char> >::find(const char *, unsigned int, unsigned int)

// FUNCTION: 0x0051D2C0 std::vector<ECBase::ECString>::empty

// FUNCTION: 0x0051D300
void GuiFSCommand::PlaySound(GuiMovie *, const char *name)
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

// FUNCTION: 0x0051D620
ECBase::ECString __cdecl ExpandDesignerTag(ECBase::ECString &tag)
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

    switch (tag.Crc32())
    {
    case kTag_CameraLeft:
        return *input->GetKeyText(L"MoveCameraLeft");
    case kTag_CameraRight:
        return *input->GetKeyText(L"MoveCameraRight");
    case kTag_ZoomInMouse:
        return *input->GetKeyText(L"ZoomIn");
    case kTag_ZoomOutMouse:
        return *input->GetKeyText(L"ZoomOut");
    case kTag_MoveForwardKey:
        return *input->GetKeyText(L"RunCharacterForward");
    case kTag_MoveBackwardKey:
        return *input->GetKeyText(L"RunCharacterBackward");
    case kTag_MoveRightKey:
        return *input->GetKeyText(L"RunCharacterRight");
    case kTag_MoveLeftKey:
        return *input->GetKeyText(L"RunCharacterLeft");
    case kTag_PauseKey:
        return *input->GetKeyText(L"TogglePause");
    case kTag_CharacterRecordKey:
        return *input->GetKeyText(L"ToggleCharacterRecord");
    case kTag_JournalKey:
        return *input->GetKeyText(L"ToggleJournal");
    case kTag_InventoryKey:
        return *input->GetKeyText(L"ToggleInventory");
    case kTag_SkillsKey:
        return *input->GetKeyText(L"ToggleSkills");
    case kTag_SpellsTalentsKey:
        return *input->GetKeyText(L"ToggleSpellsTalents");
    case kTag_AreaMapKey:
        return *input->GetKeyText(L"ToggleMap");
    case kTag_MainMenuKey:
        return *input->GetKeyText(L"ToggleMainMenu");
    case kTag_TacticsKey:
        return *input->GetKeyText(L"ToggleTactics");
    case kTag_PartySelectKey:
        return *input->GetKeyText(L"ToggleFullPartySelect");
    case kTag_SelectChar1:
        return *input->GetKeyText(L"SelectPartyMember1");
    case kTag_SelectChar2:
        return *input->GetKeyText(L"SelectPartyMember2");
    case kTag_SelectChar3:
        return *input->GetKeyText(L"SelectPartyMember3");
    case kTag_SelectChar4:
        return *input->GetKeyText(L"SelectPartyMember4");
    case kTag_SwapWeaponsKey:
        return *input->GetKeyText(L"SwapWeaponSets");
    case kTag_RunWalkKey:
        return *input->GetKeyText(L"ToggleRunWalk");
    case kTag_HoldPositionsKey:
        return *input->GetKeyText(L"ToggleHoldParty");
    case kTag_QuickSaveKey:
        return *input->GetKeyText(L"QuickSave");
    case kTag_QuickLoadKey:
        return *input->GetKeyText(L"QuickLoad");
    case kTag_HighlightKey:
        return *input->GetKeyText(L"HighlightObjects");
    case kTag_ScreenshotKey:
        return *input->GetKeyText(L"Screenshot");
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
void GuiExternal::GetValue(GuiMovie *movie, const GFxValue *args, unsigned int mode)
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
void GuiExternal::GetString(GuiMovie *movie, const GFxValue *args, unsigned int mode)
{
    GetValue(movie, args, mode);
}

// FUNCTION: 0x0051EE10
void GuiExternal::GetCurrentModuleName(GuiMovie *movie, const GFxValue *, unsigned int)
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
                    name = *record->GetLocalizedText();
                }
            }
        }
    }
    SetReturnValue(movie, GFxValue(name.c_str()));
}

// FUNCTION: 0x0051F0D0 std::_Tree<std::_Tmap_traits<unsigned int,void (__cdecl*)(GuiMovie *,char const *),std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,void (__cdecl*)(GuiMovie *,char const *)> >,0> >::_Buynode()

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
                unsigned end = s->size();
                ch = &(*s)[end];
            }
            if (*ch == L'<')
            {
                unsigned j = s->find(L'>', i);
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
    GUTF8Util::DecodeString(&text[0], utf8);
    ::ReplaceDesignerTags(&text);
    movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue(text.c_str()));
}

// FUNCTION: 0x0051F410
void GuiFSCommand::ReplaceDesignerTags(GuiMovie *movie, const char *text)
{
    int n = GUTF8Util::GetLength(text, -1);
    ECBase::ECString s;
    s.resize(n);
    GUTF8Util::DecodeString(&s[0], text, -1);
    ::ReplaceDesignerTags(&s);
    movie->SetFSCommandReturnValue(GFxValue(s.c_str()));
}

// The command table's lookup, emitted for DispatchFSCommand (DispatchExternalInterface's copy folds into it).
// FUNCTION: 0x0051F4F0 Map<unsigned int,void (__cdecl*)(GuiMovie *,char const *)>::FindValue

// FUNCTION: 0x0051F550 ECBase::ECDynArray<ECBase::ECString>::IndexOf

// From src/GUI/0x0051F5F0_GuiCommands_DispatchFSCommand.cpp
// FUNCTION: 0x0051F5F0
void GuiCommands::DispatchFSCommand(GuiMovie *movie, const char *name, const char *arg)
{
    unsigned int key = Crc32((const unsigned char *)name, strlen(name));
    FSCommandFn handler = fsCommands.FindValue(key);
    if (handler)
        handler(movie, arg);
}

// From src/GUI/0x0051F640_GuiCommands_DispatchExternalInterface.cpp
// FUNCTION: 0x0051F640
void GuiCommands::DispatchExternalInterface(GuiMovie *movie, const char *name, const GFxValue *args, unsigned int count)
{
    unsigned int key = Crc32((const unsigned char *)name, strlen(name));
    ExternalInterfaceFn handler = externalInterfaceCommands.FindValue(key);
    if (handler)
        handler(movie, args, count);
}

// FUNCTION: 0x0051F6A0 std::basic_string<char,std::char_traits<char>,ECMemory::StringAllocator<char> >::substr

// FUNCTION: 0x0051F6E0
void GuiFSCommand::SetValueUnicode(GuiMovie *, const char *text)
{
    ECBase::PoolCharString s(text);
    unsigned sp = s.find(' ', 0);
    ECBase::PoolCharString name = s.substr(0, sp);
    ECBase::PoolCharString value = s.substr(sp + 1, 0xffffffff);
    int len = GUTF8Util::GetLength(value.c_str(), -1);
    ECBase::ECString wv;
    wv.resize(len);
    GUTF8Util::DecodeString(&wv[0], value.c_str(), -1);
    SmartData::IAttribute *a = SmartData::TokenManager::Get()->Find(ECBase::ECString(name.c_str()), 0);
    if (a != 0 && a != &SmartData::g_nullAttribute)
    {
        a->SetFromText(&wv);
    }
}

// FUNCTION: 0x0051F910 ECBase::ECDynArray<ECBase::ECString>::RemoveRange

// FUNCTION: 0x0051FA40
void GuiFSCommand::PopContext(GuiMovie *, const char *text)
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
            int flag = 1;
            ECBase::ECString &top = g_guiContextStack.Back();
            InputModes::Get()->Activate(&flag, top);
        }
        else
        {
            int flag = 1;
            InputModes::Get()->Deactivate(&flag, name);
        }
    }
}

// FUNCTION: 0x0051FB90 std::_Tree<std::_Tmap_traits<ECBase::ECString,unsigned int> >::insert

// FUNCTION: 0x0051FD90 std::map<unsigned int,void (__cdecl*)(GuiMovie *,char const *),std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,void (__cdecl*)(GuiMovie *,char const *)> > >::operator[]

// FUNCTION: 0x0051FE10 std::map<ECBase::ECString,unsigned int>::operator[]

// FUNCTION: 0x0051FEF0 std::operator<<<wchar_t,std::char_traits<wchar_t> >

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
                    names.push_back(*it.GetName());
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
void GuiFSCommand::PushContext(GuiMovie *, const char *text)
{
    ECBase::ECString name(text);
    {
        ECBase::ECString entry(text);
        g_guiContextStack.push_back(entry);
    }
    int flag = 1;
    InputModes::Get()->Activate(&flag, name);
}

// FUNCTION: 0x00520660 WideStringStream::operator<<<char const *>

// FUNCTION: 0x005206A0
int Input::InputNameTable::GetId(const ECBase::ECString &name)
{
    if (map.map.find(name) == map.map.end())
        return 0;
    return map.map[name];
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
    unsigned col = Hash(key.ToLowerAscii());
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

// Folded at 0x008822F0 with the body annotated in InputWord.cpp (address library folds row):
// Input::InputNameTable::~InputNameTable (the exe folds this body with InputNames::~InputNames)
Input::InputNameTable::~InputNameTable()
{
}

// FUNCTION: 0x00521840
void GuiFSCommand::EnableGameState(GuiMovie *, const char *text)
{
    ECBase::ECString name(text);
    unsigned idx = name.find(L' ', 0);
    ECBase::ECString group = name.CheckedSubstring(0, idx);
    ECBase::ECString action = name.CheckedSubstring(idx + 1, 0xffffffff);
    int id = Input::InputNameTable::Get()->GetId(action);
    InputModes::Get()->Group(group).AllowInput(id);
}

// FUNCTION: 0x00521940
void GuiFSCommand::BlockGameState(GuiMovie *, const char *text)
{
    ECBase::ECString name(text);
    unsigned pos = name.find(L' ', 0);
    ECBase::ECString group = name.CheckedSubstring(0, pos);
    ECBase::ECString action = name.CheckedSubstring(pos + 1, 0xffffffff);
    int input = Input::InputNameTable::Get()->GetId(action);
    InputModes::Get()->Group(group).BarInput(input);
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
    RegisterFSCommand(L"Warning", GuiFSCommand::Warning);
    RegisterFSCommand(L"AddTokenObserver", GuiFSCommand::AddTokenObserver);
    RegisterFSCommand(L"RemoveTokenObserver", GuiFSCommand::RemoveTokenObserver);
    RegisterFSCommand(L"RemoveTokenObserverByID", GuiFSCommand::RemoveTokenObserverByID);
    RegisterFSCommand(L"SendMessage", GuiFSCommand::SendMessage);
    RegisterFSCommand(L"PostMessage", GuiFSCommand::PostMessage);
    RegisterFSCommand(L"LoadMovie", GuiFSCommand::LoadMovie);
    RegisterFSCommand(L"PlayMovie", GuiFSCommand::PlayMovie);
    RegisterFSCommand(L"StopMovie", GuiFSCommand::StopMovie);
    RegisterFSCommand(L"HideGuiScene", GuiFSCommand::HideGuiScene);
    RegisterFSCommand(L"LoadModule", GuiFSCommand::LoadModule);
    RegisterFSCommand(L"QuitGame", GuiFSCommand::QuitGame);
    RegisterFSCommand(L"PlaySound", GuiFSCommand::PlaySound);
    RegisterFSCommand(L"GetValue", GuiFSCommand::GetValue);
    RegisterFSCommand(L"SetValue", GuiFSCommand::SetValue);
    RegisterFSCommand(L"SetValueUnicode", GuiFSCommand::SetValueUnicode);
    RegisterFSCommand(L"GetNumMembers", GuiFSCommand::GetNumMembers);
    RegisterFSCommand(L"ListMemberNames", GuiFSCommand::ListMemberNames);
    RegisterFSCommand(L"SetTimeScale", GuiFSCommand::SetTimeScale);
    RegisterFSCommand(L"ReplaceDesignerTags", GuiFSCommand::ReplaceDesignerTags);
    RegisterFSCommand(L"Get2DAHash", GuiFSCommand::Get2DAHash);
    RegisterFSCommand(L"GetNum2DARows", GuiFSCommand::GetNum2DARows);
    RegisterFSCommand(L"Get2DAValue", GuiFSCommand::Get2DAValue);
    RegisterFSCommand(L"Get2DAValueByColumnName", GuiFSCommand::Get2DAValueByColumnName);
    RegisterFSCommand(L"Get2DAValueByIndex", GuiFSCommand::Get2DAValueByIndex);
    RegisterFSCommand(L"Get2DAValueByRowIndexColumnHash", GuiFSCommand::Get2DAValueByRowIndexColumnHash);
    RegisterFSCommand(L"Get2DAValueByRowIndexColumnName", GuiFSCommand::Get2DAValueByRowIndexColumnName);
    RegisterFSCommand(L"GetNumM2DARows", GuiFSCommand::GetNum2DARows);
    RegisterFSCommand(L"GetM2DAValue", GuiFSCommand::GetM2DAValue);
    RegisterFSCommand(L"GetM2DAValueByIndex", GuiFSCommand::GetM2DAValueByIndex);
    RegisterFSCommand(L"GetTlkString", GuiFSCommand::GetTlkString);
    RegisterFSCommand(L"PlayGUISound", GuiFSCommand::PlayGUISound);
    RegisterFSCommand(L"StopGUISound", GuiFSCommand::StopGUISound);
    RegisterFSCommand(L"AdvanceFrame", GuiFSCommand::AdvanceFrame);
    RegisterFSCommand(L"CreateContext", GuiFSCommand::CreateContext);
    RegisterFSCommand(L"PushContext", GuiFSCommand::PushContext);
    RegisterFSCommand(L"PopContext", GuiFSCommand::PopContext);
    RegisterFSCommand(L"ActivateContext", GuiFSCommand::ActivateContext);
    RegisterFSCommand(L"DeactivateContext", GuiFSCommand::DeactivateContext);
    RegisterFSCommand(L"EnableGameState", GuiFSCommand::EnableGameState);
    RegisterFSCommand(L"BlockGameState", GuiFSCommand::BlockGameState);
    RegisterFSCommand(L"BlockGameStatesByDefault", GuiFSCommand::BlockGameStatesByDefault);
    RegisterFSCommand(L"EnableGameMessage", GuiFSCommand::EnableGameMessage);
    RegisterFSCommand(L"BlockGameMessage", GuiFSCommand::BlockGameMessage);
    RegisterFSCommand(L"BlockGameMessagesByDefault", GuiFSCommand::BlockGameMessagesByDefault);
    RegisterFSCommand(L"GetGameStateValue_Bool", GetGameStateValue_NoOp);
    RegisterFSCommand(L"GetGameStateValue_Int", GetGameStateValue_NoOp);
    RegisterFSCommand(L"GetGameStateValue_Float", GuiFSCommand::GetGameStateValue_Float);
    RegisterFSCommand(L"GetGameStateValue_Point", GetGameStateValue_NoOp);
    RegisterFSCommand(L"FormatFloat", GuiFSCommand::FormatFloat);
    RegisterFSCommand(L"SetCursor", GuiFSCommand::SetCursor);
    RegisterExternalInterface(L"AddTokenObserver", GuiExternal::AddTokenObserver);
    RegisterExternalInterface(L"AddTokenObserverWithID", GuiExternal::AddTokenObserverWithID);
    RegisterExternalInterface(L"GetValue", GuiExternal::GetValue);
    RegisterExternalInterface(L"GetNumber", GuiExternal::GetNumber);
    RegisterExternalInterface(L"GetString", GuiExternal::GetString);
    RegisterExternalInterface(L"ReplaceDesignerTags", GuiExternal::ReplaceDesignerTags);
    RegisterExternalInterface(L"SendTelemetryInfo", GuiExternal::SendTelemetryInfo);
    RegisterExternalInterface(L"SendMessage", GuiExternal::SendMessage);
    RegisterExternalInterface(L"FilterKeyboardInput", GuiExternal::FilterKeyboardInput);
    RegisterExternalInterface(L"GetCurrentModuleName", GuiExternal::GetCurrentModuleName);
    RegisterExternalInterface(L"GetMainModuleName", GuiExternal::GetMainModuleName);
    RegisterExternalInterface(L"AbilityExists", GuiExternal::AbilityExists);
}

// FUNCTION: 0x00ACF3B0 `dynamic initializer for 'DAT_00c314a4''
// FUNCTION: 0x00ACF3E0 `dynamic initializer for 'DAT_00c314dc''
// FUNCTION: 0x00ACF410 `dynamic initializer for 'DAT_00c31514''
// FUNCTION: 0x00ACF440 `dynamic initializer for 'DAT_00c3154c''
// FUNCTION: 0x00ACF470 `dynamic initializer for 'DAT_00c31584''
// FUNCTION: 0x00ACF490 `dynamic initializer for 'DAT_00c315a0''
// FUNCTION: 0x00ACF4B0 `dynamic initializer for 'g_guiContextStack''
// FUNCTION: 0x00ACF4D0 `dynamic initializer for 'DAT_00c315cc''
// FUNCTION: 0x00AD5BE0 `PlayMovieMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD5BF0 `StopMovieMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD5C00 `PushGUIScreenMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD5C10 `dynamic atexit destructor for 'DAT_00c31584''
// FUNCTION: 0x00AD5C20 `dynamic atexit destructor for 'DAT_00c315a0''
// FUNCTION: 0x00AD5C30 `dynamic atexit destructor for 'DAT_00c315cc''
// FUNCTION: 0x00AD5C40 `dynamic atexit destructor for 'g_guiContextStack''
// FUNCTION: 0x00AD5C50 `dynamic atexit destructor for 'DAT_00c314a4''
// FUNCTION: 0x00AD5C60 `dynamic atexit destructor for 'DAT_00c314dc''
// FUNCTION: 0x00AD5C70 `dynamic atexit destructor for 'DAT_00c31514''
// FUNCTION: 0x00AD5C80 `dynamic atexit destructor for 'DAT_00c3154c''
