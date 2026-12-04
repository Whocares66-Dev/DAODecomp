#include "GuiFSCommand.h"
#include "ECBase/ECString.h"
#include "GUI/ScaleformManager.h"
#include <new>
#include "PlayMovieMessage.h"
#include "EclipseGame.h"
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
#include "ECBase/ECDynArray.h"
#include <stdlib.h>
#include "WideStringStream.h"
#include "CRules.h"
#include "C2DASource.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CCCreatureStats.h"
#include "GuiAbilityRecords.h"
#include "SmartData/TokenManager.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/MemberIterator.h"
#include "StopMovieMessage.h"
#include "DateTimeLocalization.h"
#include "LocString.h"
#include "Input.h"
#include "OnlineFeatures.h"
#include "CCObject.h"
#include "IGUISystem.h"
#include <string>
#include "PushGUIScreenMessage.h"
#include "AddInsManager.h"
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
// Startup-constructed string immediately following g_guiContextStack (0x00C315CC; init 0x00ACF4D0, atexit 0x00AD5C30).
static ECBase::ECString s_guiContextName;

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

extern AddInsManager g_addInsManager;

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
    ECBase::ECString *s = reinterpret_cast<ECBase::ECString *>(&str);
    movie->SetTimeScale(s->WideToFloat());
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

// FUNCTION: 0x0051F6E0
void GuiFSCommand::SetValueUnicode(int unused, const char *text)
{
    std::string s(text);
    unsigned sp = s.find(' ', 0);
    std::string name = s.substr(0, sp);
    std::string value = s.substr(sp + 1, 0xffffffff);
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

// FUNCTION: 0x00714770
void GuiFSCommand::ListTacticItems(GuiMovie *param_1, char *param_2)
{
    ECBase::ECDynArray<int> items(0);
    int target = atoi(param_2);
    PartyTactics::ListItems(target, reinterpret_cast<std::vector<unsigned int> *>(&items));
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, items.GetData(),
                                              items.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714860
void GuiFSCommand::ListTacticTargets(GuiMovie *param_1, char *param_2)
{
    ECBase::ECDynArray<unsigned int> ids(0);
    ECBase::ECDynArray<unsigned int> objects(0);
    unsigned creature = atoi(param_2);
    PartyTactics::ListTargets(creature, &ids, &objects);
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, ids.GetData(), ids.size(),
                                              GFxMovie::SV_Sticky);
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "_root.fsc_retval2", 0, objects.GetData(),
                                              objects.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714A00
void GuiFSCommand::ListTacticBaseConditions(GuiMovie *param_1, char *param_2)
{
    ECBase::ECDynArray<unsigned int> items(0);
    int n = atoi(param_2);
    PartyTactics::ListBaseConditions(n, &items);
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, items.GetData(),
                                              items.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714AF0
void GuiFSCommand::ListTacticConditions(GuiMovie *movie, const char *text)
{
    ECBase::ECDynArray<unsigned int> ids(0);
    ECBase::ECDynArray<unsigned int> objects(0);
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    int first = str.CheckedSubstring(0, pos).WideToLongSigned();
    int second = str.CheckedSubstring(pos + 1, 0xffffffff).WideToLongSigned();
    PartyTactics::ListConditions(first, second, &ids, &objects);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, ids.GetData(), ids.size(),
                                            GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "_root.fsc_retval2", 0, objects.GetData(), objects.size(),
                                            GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714D30
void GuiFSCommand::ListTacticModalAbilities(GuiMovie *param_1, char *param_2)
{
    ECBase::ECDynArray<unsigned int> items(0);
    int n = atoi(param_2);
    PartyTactics::ListModalAbilities(n, &items);
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, items.GetData(),
                                              items.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714E20
void GuiFSCommand::ListTacticActions(GuiMovie *movie, const char *text)
{
    WideStringStream stream;
    stream << text;
    unsigned creature = 0xffffffff;
    stream.stream >> creature;
    int target = 0;
    stream.stream >> target;
    int conditionBase = 0;
    stream.stream >> conditionBase;
    ECBase::ECDynArray<unsigned int> actions(0);
    PartyTactics::ListCommands(creature, target, conditionBase, &actions);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, actions.GetData(),
                                            actions.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714FD0
void GuiFSCommand::ListTacticAbilities(GuiMovie *movie, const char *text)
{
    WideStringStream stream;
    stream << text;
    unsigned creature = 0xffffffff;
    stream.stream >> creature;
    int target = 0;
    stream.stream >> target;
    int conditionBase = 0;
    stream.stream >> conditionBase;
    ECBase::ECDynArray<unsigned int> abilities(0);
    PartyTactics::ListAbilities(creature, target, conditionBase, &abilities);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, abilities.GetData(),
                                            abilities.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00715180
void GuiFSCommand::CreatureCanUseItem(GuiMovie *movie, const char *name)
{
    ECBase::ECString fallback(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int cid = 0xffffffff;
    ss.stream >> cid;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    CCItem *item = g_clientExoApp->GetItemById(cid);
    if (creature != 0 && item != 0)
    {
        int canUse = creature->ForScript_CanUseItem(item);
        movie->SetFSCommandReturnValue(GFxValue((Double)canUse));
    }
}

// FUNCTION: 0x007152F0
void GuiFSCommand::GetItemStat(GuiMovie *movie, const char *name)
{
    ECBase::ECString fallback(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int stat = 0;
    ss.stream >> stat;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
    {
        movie->SetFSCommandReturnValue(GFxValue((Double)item->GetStat(stat)));
    }
}

// out of line in the exe (0x0053CC40), its body visible in this unit
template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x00715440
void GuiFSCommand::GetItemRequirements(GuiMovie *movie, const char *name)
{
    ECBase::ECString arg(name);
    WideStringStream ss;
    ss << name;
    ECBase::ECString result;
    unsigned int itemId = 0xFFFFFFFF;
    ss.stream >> itemId;
    unsigned int creatureId = 0xFFFFFFFF;
    ss.stream >> creatureId;

    ECBase::ECString prefix = *LocString(0x5213a).GetText() + ": ";
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (item != 0)
    {
        if (!item->IgnoresRequirements())
        {
            for (int i = 0; i < item->GetRequirementCount(); ++i)
            {
                float value = 0.0f;
                int property = 0;
                bool meets = true;
                // Reconstruction workaround, not recovered source: never runs and emits no code. The
                // original keeps meets in memory with its `true` stored before GetRequirement; taking
                // its address in dead code (likely a compiled-out debug macro) does the same in VC8.
                if (false)
                    ss.stream >> meets;
                item->GetRequirement(i, &property, &value, creature);
                if (property != 0)
                {
                    if (creature != 0)
                        meets = creature->MeetsItemRequirement(item, i);
                    int strref = 0;
                    ECBase::ECString desc = prefix + ECBase::ECString((long)value, (const wchar_t *)0);
                    C2DASource *table = g_rules->gdaStore->FindTable(0x62);
                    if (table != 0)
                    {
                        table->GetIntByRowId(property, 0xafea8efb, &strref);
                        if (strref == 0)
                        {
                            ECBase::ECString text;
                            table->GetStringByRowId(property, 0x1f872a59, &text);
                            desc.append(L" ?(" + text + L")");
                        }
                        else
                        {
                            desc.append(L" " + *LocString(strref).GetText());
                        }
                    }
                    result.append(ECBase::ECString((long)meets, (const wchar_t *)0) + L";" + desc + L";");
                }
            }
        }
        C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
        if (table != 0)
        {
            ECBase::ECDynArray<SmartData::Attribute<int> > &props = *item->properties.GetValueAddress();
            for (unsigned int i = 0; i < props.size(); ++i)
            {
                int propType = 0;
                table->GetIntByRowId(props[i].Get(), 0x4fe5e973, &propType);
                if (propType == 3)
                {
                    int strref = 0;
                    ECBase::ECString desc;
                    table->GetIntByRowId(props[i].Get(), 0xb133f6f9, &strref);
                    if (strref == 0)
                    {
                        ECBase::ECString text;
                        table->GetStringByRowId(props[i].Get(), 0xb49ca166, &text);
                        desc = L"?(" + text + L")";
                    }
                    else
                    {
                        desc = *LocString(strref).GetText();
                    }
                    bool meets = true;
                    if (creature != 0)
                    {
                        meets = creature->MeetsItemPropertyCondition(item, i);
                    }
                    result.append(ECBase::ECString((long)meets, (const wchar_t *)0) + L";" + desc + L";");
                }
            }
        }
        if (creature != 0 && item->GetEquippableSlots() != 0 && !creature->HasEquippableSlotMatch(item))
        {
            result.append(L"0;CANNOT_EQUIP_ON_CREATURE;");
        }
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// FUNCTION: 0x00715CA0
void GuiFSCommand::HasAbility(GuiMovie *movie, const char *name)
{
    ECBase::ECString text(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int ability = 0;
    ss.stream >> ability;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        CCCreatureStats *stats = creature->stats.Get();
        if (stats != 0)
        {
            bool b = stats->HasAbility(ability, 0);
            int value = (int)b;
            movie->SetFSCommandReturnValue(GFxValue((Double)value));
        }
    }
}

// FUNCTION: 0x00715E10
void GuiFSCommand::HasAbilityPreRequisites(GuiMovie *movie, const char *name)
{
    ECBase::ECString label(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int level = 0;
    ss.stream >> level;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature)
    {
        CCCreatureStats *stats = creature->stats.Get();
        if (stats)
        {
            GFxValue ret;
            ret.SetBoolean(stats->IsAbilityAvailable(level));
            movie->SetFSCommandReturnValue(ret);
        }
    }
}

// FUNCTION: 0x00715F70
void GuiFSCommand::FirstPrereqOf(GuiMovie *movie, const char *name)
{
    ECBase::ECString label(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0;
    ss.stream >> id;
    unsigned int root = GuiAbilityRecords::FindPrereqRoot(id, 0x14);
    Double d = (Double)root;
    GFxValue v(d);
    movie->SetFSCommandReturnValue(v);
}

// FUNCTION: 0x007160B0
void GuiFSCommand::GetObjectNameByID(GuiMovie *movie, const char *name)
{
    ECBase::ECString tmp(name);
    WideStringStream ss;
    ss << name;
    unsigned id = 0xffffffff;
    ss.stream >> id;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    ECBase::ECString result(L"");
    if (obj != 0)
    {
        result = *((LocString *)obj->nameAttribute.GetValueAddress())->GetText();
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// FUNCTION: 0x00716250
void GuiFSCommand::IsModalAbilityActive(GuiMovie *movie, const char *name)
{
    ECBase::ECString key(name);
    WideStringStream ss;
    ss << name;
    unsigned id = 0xffffffff;
    ss.stream >> id;
    unsigned cc = 0;
    ss.stream >> cc;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature)
    {
        CCCreatureStats *stats = creature->stats.Get();
        unsigned value = cc;
        value = stats->activeModalAbilities.VectorContains(value);
        movie->SetFSCommandReturnValue(GFxValue((Double)(int)value));
    }
    else
    {
        GFxValue v;
        v.SetBoolean(false);
        movie->SetFSCommandReturnValue(v);
    }
}

// FUNCTION: 0x007163D0
void GuiFSCommand::HasAchievement(GuiMovie *movie, const char *name)
{
    ECBase::ECString key(name);
    WideStringStream ss;
    ss << name;
    ECBase::ECString s;
    s.ReadFrom(ss.stream);
    GFxValue ret;
    unsigned char has = EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(s);
    ret.SetBoolean(reinterpret_cast<bool &>(has));
    movie->SetFSCommandReturnValue(ret);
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

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
