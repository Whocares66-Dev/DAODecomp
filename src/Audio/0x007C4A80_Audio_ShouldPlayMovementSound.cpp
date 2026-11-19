// Candidate for 0x007C4A80 Audio::ShouldPlayMovementSound.

class CClientExoApp {
public:
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

class Sub70 {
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual int vf64();
};

class Creature {
public:
    char pad0[0x70];
    Sub70 unk70;
    char pad1[0x934 - 0x74];
    int unk934;
};

class Audio {
public:
    static unsigned char __cdecl ShouldPlayMovementSound(Creature* creature);
};

// FUNCTION: 0x007C4A80
unsigned char __cdecl Audio::ShouldPlayMovementSound(Creature* creature)
{
    int iVar1;

    if (creature->unk934 == 0xd0ed12a || creature->unk934 == -0x31f5ac98) {
        iVar1 = creature->unk70.vf64();
        if (iVar1 == 3) {
            if (g_clientExoApp == 0 ||
                (g_clientExoApp->GetGameMode() != 5 && g_clientExoApp->GetGameMode() != 4)) {
                return 0;
            }
        }
    }
    return 1;
}
