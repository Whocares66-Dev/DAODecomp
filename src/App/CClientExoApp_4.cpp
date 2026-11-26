#include "CClientExoApp.h"
#include "EclipseGame.h"

extern char DAT_00B59409;
extern char DAT_00B593FD;

class GameObject {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void* vfunc5();
    char pad0[0x14 - 0x04];
    unsigned char objectType;
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, GameObject** out);
};

class GameModeMovie {
public:
    unsigned char PlayStartupMovies();
};

class GameModeControllerInner {
public:
    char pad0[0x28];
    GameModeMovie* modeMovie;
};

class GameModeController {
public:
    char pad0[0x58];
    GameModeControllerInner* inner;
};

class EngineServices {
public:
    static EngineServices* Get();
    char GetByte_0xE4();
};




class EclipseGameData {
public:
    char pad0[0x158];
    unsigned field_0x158;
};

// From src/App/0x005D5870_CClientExoApp_GetItemById.cpp
// FUNCTION: 0x005D5870
CCItem* CClientExoApp::GetItemById(unsigned int id)
{
    GameObject* obj = 0;
    char found = objectArray->GetGameObject(id, &obj);
    if (found == DAT_00B59409 && obj != 0 && (char)obj->objectType == DAT_00B593FD) {
        return (CCItem*)(obj->vfunc5());
    }
    return (CCItem*)(0);
}

// From src/App/0x005DD5A0_CClientExoApp_PlayStartupMoviesOrReturnToStartMenu.cpp
// FUNCTION: 0x005DD5A0
void CClientExoApp::PlayStartupMoviesOrReturnToStartMenu()
{
    GameModeMovie* movie = gameModeController->inner->modeMovie;
    char b = EngineServices::Get()->GetByte_0xE4();
    if (b != 1 && movie != 0) {
        EclipseGameData* g = (EclipseGameData*)EclipseGame::Get();
        if (!(g->field_0x158 > 0) && unk204 != 0) {
            if (movie->PlayStartupMovies() != 0)
                return;
        }
    }
    ReturnToStartMenu(0);
}
