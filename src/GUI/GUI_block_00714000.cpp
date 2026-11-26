#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "WideStringStream.h"
#include "PartyTactics.h"
#include "ECBase/ECDynArray.h"
#include "gfx/GFxPlayer.h"
#include "SmartData/Attribute.h"

__forceinline int ReadInt(WideStringStream& stream) {
    int value = 0;
    stream.stream >> value;
    return value;
}

namespace GUI {
class BaseA { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); int a; };
class BaseB { public: virtual void OnNotified(void* attribute); int b[4]; };
class BaseC { public: virtual void fc(); };
class BaseD { public: virtual void fd(); int d[0x1f + 8]; };

class GUIScene : public BaseA, public BaseB, public BaseC, public BaseD {
public:
    GUIScene(const GUIScene& other);
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
};

class GUIBookback : public GUI::GUIScene {
public:
    GUIBookback(const GUIBookback& other);
    virtual ~GUIBookback();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    SmartData::Attribute<bool> attr0C0;
    SmartData::Attribute<bool> attr0D0;
    void SetShowContents(bool show);
    bool HandleMessage_HideBookFrontMessage(void* message);
};
}

class GUISystem {
public:
    virtual void unk_vt00(); virtual void unk_vt01(); virtual void unk_vt02(); virtual void unk_vt03();
    virtual void unk_vt04(); virtual void unk_vt05(); virtual void unk_vt06(); virtual void unk_vt07();
    virtual void unk_vt08(); virtual void unk_vt09(); virtual void unk_vt10(); virtual void unk_vt11();
    virtual void unk_vt12(); virtual void unk_vt13();
    virtual void unk_vt14(int code);
};

class CClientExoApp {
public:
    int pad0[0x56];
    GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

// From src/GUI/0x00714E20_GuiFSCommand_ListTacticActions.cpp
// FUNCTION: 0x00714E20
void GuiFSCommand::ListTacticActions(GuiMovie* movie, const char* text)
{
    WideStringStream stream;
    stream << text;

    unsigned creature = 0xffffffff;
    stream.stream >> creature;
    int target = ReadInt(stream);
    int conditionBase = 0;
    stream.stream >> conditionBase;

    ECBase::ECDynArray<unsigned int> actions(0);
    PartyTactics::ListCommands(creature, target, conditionBase, &actions);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0,
                                            actions.GetData(), actions.size(), GFxMovie::SV_Sticky);
}

// From src/GUI/0x00714FD0_GuiFSCommand_ListTacticAbilities.cpp
// FUNCTION: 0x00714FD0
void GuiFSCommand::ListTacticAbilities(GuiMovie* movie, const char* text)
{
    WideStringStream stream;
    stream << text;

    unsigned creature = 0xffffffff;
    stream.stream >> creature;
    int target = ReadInt(stream);
    int conditionBase = 0;
    stream.stream >> conditionBase;

    ECBase::ECDynArray<unsigned int> abilities(0);
    PartyTactics::ListAbilities(creature, target, conditionBase, &abilities);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0,
                                            abilities.GetData(), abilities.size(), GFxMovie::SV_Sticky);
}

// From src/GUI/0x00717100_GUI_GUIBookback_HandleMessage_HideBookFrontMessage.cpp
// FUNCTION: 0x00717100
bool GUI::GUIBookback::HandleMessage_HideBookFrontMessage(void* message)
{
    g_clientExoApp->guiSystem->unk_vt14(0x3c);
    return true;
}
