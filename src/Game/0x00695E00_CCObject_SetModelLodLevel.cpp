#include "CCObject.h"
// Candidate for 0x00695E00 CCObject::SetModelLodLevel.

class AnimBase {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40();
    virtual unsigned char vf44(int a, unsigned char b);
};

class AnimHolder {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual AnimBase* GetAnimation();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    int pad0[0x96];
    unsigned char unk258;
};

class GameModeController {
public:
    bool IsLoading();
};

class CClientExoApp {
public:
    int pad0[0x114 / 4];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00695E00
unsigned char CCObject::SetModelLodLevel(int level)
{
    unsigned char result = 0;
    if (EclipseGame::Get()->unk258)
        level = 0;
    AnimBase* anim = GetAnimation();
    if (anim)
    {
        unsigned char notLoading = !g_clientExoApp->gameModeController->IsLoading();
        result = anim->vf44(level, notLoading);
    }
    return result;
}
