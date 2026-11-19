class CScriptTarget {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21(void* obj);
};

class CClientExoApp {
public:
    void* GetMapObjectById(unsigned int id);
};



extern CClientExoApp* g_clientExoApp;

class WorldMap {
public:
    int pad0[0x78 / 4];
    CScriptTarget target;
    void RefreshPlayerPins();
    void ForScript_SetWorldMapSecondary(int id);
};

// FUNCTION: 0x00700DB0
void WorldMap::ForScript_SetWorldMapSecondary(int id)
{
    if (id != -1) {
        target.vfunc21(g_clientExoApp->GetMapObjectById(id));
    } else {
        target.vfunc21(0);
    }
    RefreshPlayerPins();
}
