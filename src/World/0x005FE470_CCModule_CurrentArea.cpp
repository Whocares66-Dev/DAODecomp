class CCArea;
class CCreature;
class CCPlayer;

class CCPlayer {
public:
    CCreature* GetControlledCreature();
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    char pad0[0x45c];
    char flag45C;
};

class CCreature {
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
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual CCArea* vfA0();
};

class CCModule {
public:
    char pad0[0x388];
    CCArea* overrideArea;
    CCArea* CurrentArea();
};

// FUNCTION: 0x005FE470
CCArea* CCModule::CurrentArea()
{
    CCArea* area = overrideArea;
    if (area == 0 || area->flag45C == 0) {
        CCPlayer* p = g_clientExoApp->player;
        if (p != 0) {
            CCreature* c = p->GetControlledCreature();
            if (c != 0) {
                return c->vfA0();
            }
        }
        return 0;
    }
    return area;
}
