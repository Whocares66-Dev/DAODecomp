#include "GameMode.h"
#include "GameModePregame.h"
#include "Resources.h"  // verified class header (tools/adopt.py)
#include "EclipseGame.h"

class PregameMember {
public:
    unsigned char GetByte_0xC();
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void Slot21(int v);
};


// FUNCTION: 0x0064CD20
void GameModePregame::Update(float dt)
{
    GameMode::Update(dt);
    ProcessGUIRequest();
    PregameMember* m = (PregameMember *)(&member8C);
    if (!m->GetByte_0xC()) {
        if (reinterpret_cast<Resources*>(EclipseGame::Get())->AreCoreRimFilesLoaded()) {
            m->Slot21(1);
        }
    }
}
