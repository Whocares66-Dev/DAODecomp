#include "GuiFSCommand.h"
#include "Input/InputNameTable.h"  // verified class header (tools/adopt.py)
#include "Input.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

class GuiMovie {
public:
    void SetFSCommandReturnValue(void* value);
};

struct FSCommandValue {
    int unk0;
    int unk4;
    double value;
};

namespace GUI {
class ScaleformResourceFile {
public:
    char pad0[0x30];
    int unk30;
    bool IsValid() const;
};
}

class SomeGameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C(void* arg);
};

class EclipseGame {
public:
    char pad0[0xc8];
    SomeGameObject* gameObject;
    static EclipseGame* Get();
};

extern wchar_t DAT_00adef14;

namespace GUI {

class GUISystem {
public:
    int pad0[0x104 / 4];
    int unk104;
    void SetCursor(ECBase::ECString* name);
};

}

// From src/GUI/0x00521A40_GuiFSCommand_GetGameStateValue_Float.cpp
// FUNCTION: 0x00521A40
void GuiFSCommand::GetGameStateValue_Float(GuiMovie* movie, const char* name)
{
    int id;
    id = Input::InputNameTable::Get()->GetId(name);
    float f = Input::Get()->FloatValue(&id);
    FSCommandValue ret;
    ret.unk0 = 3;
    ret.value = (double)f;
    movie->SetFSCommandReturnValue(&ret);
}

// From src/GUI/0x00522FC0_GUI_ScaleformResourceFile_IsValid.cpp
// FUNCTION: 0x00522FC0
bool GUI::ScaleformResourceFile::IsValid() const {
    return unk30 != 0;
}

// From src/GUI/0x00523960_GUI_GUISystem_SetCursor.cpp
// FUNCTION: 0x00523960
void GUI::GUISystem::SetCursor(ECBase::ECString* name)
{
    if (name->operator==(&DAT_00adef14)) {
        EclipseGame* game = EclipseGame::Get();
        game->gameObject->vf3C(&unk104);
        return;
    }
    EclipseGame* game = EclipseGame::Get();
    game->gameObject->vf3C(name);
}
