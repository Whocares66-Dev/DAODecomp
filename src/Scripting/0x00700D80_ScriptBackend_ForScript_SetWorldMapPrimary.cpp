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

class WorldMap {
public:
    void RefreshPlayerPins();
};

extern CClientExoApp* g_clientExoApp;

class ScriptBackend {
public:
    int pad0[0x68 / 4];
    CScriptTarget target;
    void ForScript_SetWorldMapPrimary(unsigned int id);
};

// FUNCTION: 0x00700D80
void ScriptBackend::ForScript_SetWorldMapPrimary(unsigned int id)
{
    int* vt = *(int**)&target;
    void* obj = g_clientExoApp->GetMapObjectById(id);
    ((void (__thiscall*)(CScriptTarget*, void*))vt[21])(&target, obj);
    ((WorldMap*)this)->RefreshPlayerPins();
}
