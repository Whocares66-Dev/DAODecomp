#include "GuiFSCommand.h"
#include "ECBase/ECString.h"
#include "GUI/ScaleformManager.h"
#include <new>
#include "PlayMovieMessage.h"
#include "EclipseGame.h"
#include "GUI/GUIManager.h"
#include <windows.h>
#include "InputModes.h"  // verified class header (tools/adopt.py)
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

extern GUI::ScaleformManager* g_scaleformManager;

namespace Messages {
void Post(void* message, void* receiver);
}

class ContextName {
    __declspec(align(4)) char storage[sizeof(ECBase::ECString)];
    void FUN_004C4140(const char* text);

public:
    explicit ContextName(const char* text) { FUN_004C4140(text); }
    ~ContextName() { value()->~ECString(); }
    ECBase::ECString* value() { return reinterpret_cast<ECBase::ECString*>(storage); }
};

class GuiCursorHost {
public:
    int pad0[0xe4 / 4];
    ECBase::ECString cursor;
};

template<> void std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(size_type count);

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
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, items.GetData(), items.size(), GFxMovie::SV_Sticky);
}
