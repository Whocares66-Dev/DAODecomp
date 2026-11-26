#include "GuiFSCommand.h"
#include "ECBase/ECString.h"
#include "GUI/ScaleformManager.h"
#include <new>
#include "PlayMovieMessage.h"
#include "EclipseGame.h"
#include "GUI/GUIManager.h"
#include <windows.h>
#include "InputModes.h" // verified class header (tools/adopt.py)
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
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CCCreatureStats.h"
#include "GuiAbilityRecords.h"

extern CRules* g_rules;
void Gui_Get2DACellAsString(C2DASource* table, ECBase::ECString* out, int row, int column);

extern CRules* g_rules;

// 0x0051C580, a free function (no header declares it yet): the cell at (row, column) as text
void Gui_Get2DACellAsString(C2DASource* table, ECBase::ECString* out, int row, int column);

// the column name's hash, inline: Crc32Wide over the lowered copy's characters
__forceinline unsigned int Hash(const ECBase::ECString& s)
{
    return Crc32Wide(s.c_str(), s.size());
}

extern CRules* g_rules;

// the column name's hash, inline: Crc32Wide over the lowered copy's characters
__forceinline unsigned int HashLower(const ECBase::ECString& s)
{
    return Crc32Wide(s.c_str(), s.size());
}

extern GUI::ScaleformManager* g_scaleformManager;

namespace Messages
{
void Post(void* message, void* receiver);
}

class ContextName
{
    __declspec(align(4)) char storage[sizeof(ECBase::ECString)];
    void FUN_004C4140(const char* text);

public:
    explicit ContextName(const char* text) { FUN_004C4140(text); }
    ~ContextName() { value()->~ECString(); }
    ECBase::ECString* value() { return reinterpret_cast<ECBase::ECString*>(storage); }
};

class GuiCursorHost
{
public:
    int pad0[0xe4 / 4];
    ECBase::ECString cursor;
};

template <>
void std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(
    size_type count);

void ReplaceDesignerTags(ECBase::ECString* text);

extern std::vector<ECBase::ECString> g_guiContextStack;

// From src/GUI/0x0051B3A0_GuiFSCommand_Warning.cpp

// FUNCTION: 0x0051B3A0
void GuiFSCommand::Warning(int unused, const char* text)
{
    ECBase::ECString local(text);
}

// From src/GUI/0x0051B720_GuiFSCommand_LoadMovie.cpp
// FUNCTION: 0x0051B720
void GuiFSCommand::LoadMovie(int unused, const char* name)
{
    g_scaleformManager->PreloadMovieDef(name);
}

// From src/GUI/0x0051B790_GuiFSCommand_PlayMovie.cpp
// FUNCTION: 0x0051B790
void GuiFSCommand::PlayMovie(int unused, const wchar_t* name)
{
    Messages::Post(new PlayMovieMessage(name), g_scaleformManager);
}

// From src/GUI/0x0051BB50_GuiFSCommand_QuitGame.cpp
// FUNCTION: 0x0051BB50
void GuiFSCommand::QuitGame()
{
    EclipseGame::Get()->Shutdown();
}

// From src/GUI/0x0051BC50_GuiFSCommand_StopGUISound.cpp
// FUNCTION: 0x0051BC50
void GuiFSCommand::StopGUISound(int unused, const char* text)
{
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    ECBase::ECString first = str.CheckedSubstring(0, pos);
    int row = first.WideToLongSigned();
    ECBase::ECString column = str.CheckedSubstring(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->StopGUISound(row, column);
}

// From src/GUI/0x0051BEE0_GuiFSCommand_SetTimeScale.cpp
// FUNCTION: 0x0051BEE0
void GuiFSCommand::SetTimeScale(GuiMovie* movie, const char* text)
{
    ECBase::ECString str(text);
    ECBase::ECString* s = reinterpret_cast<ECBase::ECString*>(&str);
    movie->SetTimeScale(s->WideToFloat());
}

// From src/GUI/0x0051BF70_GuiFSCommand_CreateContext.cpp
// FUNCTION: 0x0051BF70
void GuiFSCommand::CreateContext(int unused, const char* text)
{
    ECBase::ECString name(text);
    static_cast<InputModes*>(InputModes::Get())->DefineGroup(name);
}

// From src/GUI/0x0051C000_GuiFSCommand_ActivateContext.cpp
// FUNCTION: 0x0051C000
void GuiFSCommand::ActivateContext(int unused, const char* text)
{
    ContextName name(text);
    static_cast<InputModes*>(InputModes::Get())->Push(name.value());
}

// From src/GUI/0x0051C090_GuiFSCommand_DeactivateContext.cpp
// FUNCTION: 0x0051C090
void GuiFSCommand::DeactivateContext(int unused, const char* name)
{
    ECBase::ECString local(name);
    static_cast<InputModes*>(InputModes::Get())->Pop(local);
}

// From src/GUI/0x0051C120_GuiFSCommand_BlockGameStatesByDefault.cpp
// FUNCTION: 0x0051C120
void GuiFSCommand::BlockGameStatesByDefault(int unused, const char* text)
{
    ECBase::ECString local(text);
    // Group's argument is pushed before Get is called: the call's arguments come before its object.
    static_cast<InputModes*>(InputModes::Get())->Group(local).unk1 = 1;
}

// From src/GUI/0x0051C1B0_GuiFSCommand_EnableGameMessage.cpp
// FUNCTION: 0x0051C1B0
void GuiFSCommand::EnableGameMessage(int unused, const char* text)
{
    ECBase::ECString full(text);
    unsigned sp = full.find(L' ', 0);
    ECBase::ECString a = full.CheckedSubstring(0, sp);
    ECBase::ECString b = full.CheckedSubstring(sp + 1, -1);
    static_cast<InputModes*>(InputModes::Get())->Group(a).Allow(b);
}

// From src/GUI/0x0051C2A0_GuiFSCommand_BlockGameMessage.cpp
// FUNCTION: 0x0051C2A0
void GuiFSCommand::BlockGameMessage(int unused, const char* text)
{
    ECBase::ECString full(text);
    unsigned pos = full.find(L' ', 0);
    ECBase::ECString first = full.CheckedSubstring(0, pos);
    ECBase::ECString second = full.CheckedSubstring(pos + 1, 0xffffffff);
    static_cast<InputModes*>(InputModes::Get())->Group(first).Bar(second);
}

// From src/GUI/0x0051C390_GuiFSCommand_BlockGameMessagesByDefault.cpp
// FUNCTION: 0x0051C390
void GuiFSCommand::BlockGameMessagesByDefault(int unused, const char* text)
{
    ECBase::ECString local(text);
    static_cast<InputModes*>(InputModes::Get())->Group(local).unk0 = true;
}

// From src/GUI/0x0051C420_GuiFSCommand_SetCursor.cpp
// FUNCTION: 0x0051C420
void GuiFSCommand::SetCursor(GuiCursorHost* host, const char* text)
{
    ECBase::ECString local(text);
    host->cursor = local;
}

// From src/GUI/0x0051F410_GuiFSCommand_ReplaceDesignerTags.cpp
// FUNCTION: 0x0051F410
void GuiFSCommand::ReplaceDesignerTags(GuiMovie* movie, const char* text)
{
    int n = GUTF8Util::GetLength(text, -1);
    ECBase::ECString s;
    s.resize(n);
    GUTF8Util::DecodeString((wchar_t*)s.c_str(), text, -1);
    ::ReplaceDesignerTags(&s);
    movie->SetFSCommandReturnValue(GFxValue(s.c_str()));
}

// From src/GUI/0x005205A0_GuiFSCommand_PushContext.cpp
// FUNCTION: 0x005205A0
void GuiFSCommand::PushContext(int unused, const char* text)
{
    ECBase::ECString name(text);
    {
        ECBase::ECString entry(text);
        g_guiContextStack.push_back(entry);
    }
    char flag[4];
    *(int*)flag = 1;
    ((InputModes*)InputModes::Get())->Activate((int*)flag, name);
}

// From src/GUI/0x00521840_GuiFSCommand_EnableGameState.cpp
// FUNCTION: 0x00521840
void GuiFSCommand::EnableGameState(int unused, const char* text)
{
    ECBase::ECString name(text);
    unsigned idx = name.find(L' ', 0);
    ECBase::ECString group = name.CheckedSubstring(0, idx);
    ECBase::ECString action = name.CheckedSubstring(idx + 1, 0xffffffff);
    unsigned int id = Input::InputNameTable::Get()->GetId(action);
    ((InputModes*)InputModes::Get())->Group(group).AllowInput(&id);
}

// From src/GUI/0x00521940_GuiFSCommand_BlockGameState.cpp
// FUNCTION: 0x00521940
void GuiFSCommand::BlockGameState(int unused, const char* text)
{
    ECBase::ECString local64(text);
    unsigned pos = local64.find(L' ', 0);
    ECBase::ECString local2c = local64.CheckedSubstring(0, pos);
    ECBase::ECString local48 = local64.CheckedSubstring(pos + 1, 0xffffffff);
    unsigned input = Input::InputNameTable::Get()->GetId(local48);
    ((InputModes*)InputModes::Get())->Group(local2c).BarInput(&input);
}

// From src/GUI/0x00714770_GuiFSCommand_ListTacticItems.cpp
// FUNCTION: 0x00714770
void GuiFSCommand::ListTacticItems(GuiMovie* param_1, char* param_2)
{
    ECBase::ECDynArray<unsigned int> items(0);
    int target = atoi(param_2);
    PartyTactics::ListItems(target, &items);
    param_1->GetMovieView()->SetVariableArray(
        GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, items.GetData(), items.size(), GFxMovie::SV_Sticky);
}

// From src/GUI/0x005207A0_GuiFSCommand_RemoveTokenObserverByID.cpp
// FUNCTION: 0x005207A0
void GuiFSCommand::RemoveTokenObserverByID(GuiMovie* movie, const char* name)
{
    unsigned int id;
    WideStringStream ss;
    ss << name;
    id = 0;
    ss.stream >> id;
    movie->RemoveTokenObserverByID(id);
}

// From src/GUI/0x00520870_GuiFSCommand_GetM2DAValueByIndex.cpp
// FUNCTION: 0x00520870
void GuiFSCommand::GetM2DAValueByIndex(GuiMovie* movie, const char* text)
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
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(parsedTable);
    if (src != 0) {
        int cellType = -1;
        src->GetCellTypeByIndices(rowIndex, col, &cellType);
        if (cellType == 1) {
            int value = 0;
            src->GetIntByIndices(rowIndex, col, &value);
            ret.SetNumber((double)value);
        } else if (cellType == 2) {
            float value = 0.0f;
            src->GetFloatByIndices(rowIndex, col, &value);
            ret.SetNumber((double)value);
        } else if (cellType == 3) {
            bool b = false;
            src->GetBoolByIndices(rowIndex, col, (unsigned char*)&b);
            ret.SetBoolean(b);
        } else if (cellType == 0 || cellType == 4) {
            src->GetStringByIndices(rowIndex, col, &s);
            ret.SetStringW(s.c_str());
        }
    }
    movie->SetFSCommandReturnValue(ret);
}

// From src/GUI/0x00520AD0_GuiFSCommand_GetM2DAValue.cpp
// FUNCTION: 0x00520AD0
void GuiFSCommand::GetM2DAValue(GuiMovie* movie, const char* text)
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
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(parsedTable);
    if (src != 0) {
        int cellType = -1;
        src->GetCellTypeByRowId(rowId, col, &cellType);
        if (cellType == 1) {
            int value = 0;
            src->GetIntByRowId(rowId, col, &value);
            ret.SetNumber((double)value);
        } else if (cellType == 2) {
            float value = 0.0f;
            src->GetFloatByRowId(rowId, col, &value);
            ret.SetNumber((double)value);
        } else if (cellType == 3) {
            bool b = false;
            src->GetBoolByRowId(rowId, col, (unsigned char*)&b);
            ret.SetBoolean(b);
        } else if (cellType == 0 || cellType == 4) {
            src->GetStringByRowId(rowId, col, &s);
            ret.SetStringW(s.c_str());
        }
    }
    movie->SetFSCommandReturnValue(ret);
}

// From src/GUI/0x00520D30_GuiFSCommand_Get2DAValue.cpp
// FUNCTION: 0x00520D30
void GuiFSCommand::Get2DAValue(GuiMovie* movie, const char* text)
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
    stream.stream >> (unsigned int&)col;
    ECBase::ECString result;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(inputTable);
    if (table != 0) {
        const int rowId = inputRow;
        int type = -1;
        table->GetCellTypeByRowId(rowId, col, &type);
        if (type == 1) {
            int intVal = 0;
            table->GetIntByRowId(rowId, col, &intVal);
            result.IntToWide(intVal);
        } else if (type == 2) {
            float f = 0.0f;
            table->GetFloatByRowId(rowId, col, &f);
            result.FloatToWide(f);
        } else if (type == 3) {
            unsigned char b = 0;
            table->GetBoolByRowId(rowId, col, &b);
            result.IntToWide(b ? 1 : 0);
        } else if (type == 0 || type == 4) {
            table->GetStringByRowId(rowId, col, &result);
        }
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// From src/GUI/0x00520F80_GuiFSCommand_Get2DAValueByRowIndexColumnHash.cpp
// FUNCTION: 0x00520F80
void GuiFSCommand::Get2DAValueByRowIndexColumnHash(GuiMovie* movie, const char* name)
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
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(tableId);
    if (src != 0) {
        int column = src->FindColumn(columnHash);
        if (column != -1) {
            Gui_Get2DACellAsString(src, &result, row, column);
        }
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// From src/GUI/0x005215D0_GuiFSCommand_Get2DAValueByIndex.cpp
// FUNCTION: 0x005215D0
void GuiFSCommand::Get2DAValueByIndex(GuiMovie* movie, const char* name)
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
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(tableId);
    if (src != 0) {
        Gui_Get2DACellAsString(src, &result, row, columnHash);
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// From src/GUI/0x00715180_GuiFSCommand_CreatureCanUseItem.cpp
// FUNCTION: 0x00715180
void GuiFSCommand::CreatureCanUseItem(GuiMovie* movie, const char* name)
{
    ECBase::ECString fallback(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int cid = 0xffffffff;
    ss.stream >> cid;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    CCItem* item = g_clientExoApp->GetItemById(cid);
    if (creature != 0 && item != 0) {
        int canUse = creature->ForScript_CanUseItem(item);
        movie->SetFSCommandReturnValue(GFxValue((Double)canUse));
    }
}

// From src/GUI/0x007152F0_GuiFSCommand_GetItemStat.cpp
// FUNCTION: 0x007152F0
void GuiFSCommand::GetItemStat(GuiMovie* movie, const char* name)
{
    ECBase::ECString fallback(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int stat = 0;
    ss.stream >> stat;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0) {
        movie->SetFSCommandReturnValue(GFxValue((Double)item->GetStat(stat)));
    }
}

// From src/GUI/0x00715CA0_GuiFSCommand_HasAbility.cpp
// FUNCTION: 0x00715CA0
void GuiFSCommand::HasAbility(GuiMovie* movie, const char* name)
{
    ECBase::ECString text(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int ability = 0;
    ss.stream >> ability;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        CCCreatureStats* stats = creature->stats.Get();
        if (stats != 0) {
            bool b = stats->HasAbility(ability, 0);
            int value = (int)b;
            movie->SetFSCommandReturnValue(GFxValue((Double)value));
        }
    }
}

// From src/GUI/0x00715E10_GuiFSCommand_HasAbilityPreRequisites.cpp
// FUNCTION: 0x00715E10
void GuiFSCommand::HasAbilityPreRequisites(GuiMovie* movie, const char* name)
{
    ECBase::ECString label(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int level = 0;
    ss.stream >> level;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature) {
        CCCreatureStats* stats = creature->stats.Get();
        if (stats) {
            GFxValue ret;
            ret.SetBoolean(stats->IsAbilityAvailable(level));
            movie->SetFSCommandReturnValue(ret);
        }
    }
}

// From src/GUI/0x00715F70_GuiFSCommand_FirstPrereqOf.cpp
// FUNCTION: 0x00715F70
void GuiFSCommand::FirstPrereqOf(GuiMovie* movie, const char* name)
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

// From src/GUI/0x00716250_GuiFSCommand_IsModalAbilityActive.cpp
// FUNCTION: 0x00716250
void GuiFSCommand::IsModalAbilityActive(GuiMovie* movie, const char* name)
{
    ECBase::ECString key(name);
    WideStringStream ss;
    ss << name;
    unsigned id = 0xffffffff;
    ss.stream >> id;
    unsigned cc = 0;
    ss.stream >> cc;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature) {
        CCCreatureStats* stats = creature->stats.Get();
        unsigned value = cc;
        value = stats->activeModalAbilities.VectorContains(value);
        movie->SetFSCommandReturnValue(GFxValue((Double)(int)value));
    } else {
        GFxValue v;
        v.SetBoolean(false);
        movie->SetFSCommandReturnValue(v);
    }
}

// From src/GUI/0x00521120_GuiFSCommand_Get2DAValueByRowIndexColumnName.cpp
// FUNCTION: 0x00521120
void GuiFSCommand::Get2DAValueByRowIndexColumnName(GuiMovie* movie, const char* name)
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
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(tableId);
    if (src != 0) {
        unsigned int crc = Hash(column.ToLowerAscii());
        int col = src->FindColumn(crc);
        if (col != -1)
            Gui_Get2DACellAsString(src, &result, row, col);
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// From src/GUI/0x00521320_GuiFSCommand_Get2DAValueByColumnName.cpp
// FUNCTION: 0x00521320
void GuiFSCommand::Get2DAValueByColumnName(GuiMovie* movie, const char* text)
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
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(inputTable);
    if (table != 0) {
        const int rowId = inputRow;
        int type = -1;
        table->GetCellTypeByRowId(rowId, col, &type);
        if (type == 1) {
            int intVal = 0;
            table->GetIntByRowId(rowId, col, &intVal);
            result.IntToWide(intVal);
        } else if (type == 2) {
            float f = 0.0f;
            table->GetFloatByRowId(rowId, col, &f);
            result.FloatToWide(f);
        } else if (type == 3) {
            unsigned char b = 0;
            table->GetBoolByRowId(rowId, col, &b);
            result.IntToWide(b ? 1 : 0);
        } else if (type == 0 || type == 4) {
            table->GetStringByRowId(rowId, col, &result);
        }
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}
