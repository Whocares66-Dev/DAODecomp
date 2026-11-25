#include "Resources.h"  // verified class header (tools/adopt.py)
#include "EclipseGame.h"
class GameMode {
public:
    int pad0[0x84 / 4];
    void Update(float dt);
    void ProcessGUIRequest();
};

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

class GameModePregame : public GameMode {
public:
    int pad84[2];
    PregameMember member8C;
    void Update(float dt);
};

// FUNCTION: 0x0064CD20
void GameModePregame::Update(float dt)
{
    GameMode::Update(dt);
    ProcessGUIRequest();
    PregameMember* m = &member8C;
    if (!m->GetByte_0xC()) {
        EclipseGame::Get();
        // Preserve the original unused this-register setup for this static call.
        __asm mov ecx, eax
        if (Resources::AreCoreRimFilesLoaded()) {
            m->Slot21(1);
        }
    }
}
