class Stub {
public:
    void* GetAddress_0xC();
};

class WorldMapEncounterState {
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
};

class WorldMap {
public:
    void ForScript_OpenPrimaryWorldMap();
};

class ScriptBackend {
public:
    int pad0[0xa8 / 4];
    WorldMapEncounterState worldMapState;
    void ForScript_OpenPrimaryWorldMap();
    void ForScript_WorldMapCompleteRandomEncounter();
};

// FUNCTION: 0x00700A60
void ScriptBackend::ForScript_WorldMapCompleteRandomEncounter()
{
    int* p = (int*)((Stub*)&worldMapState)->GetAddress_0xC();
    *p = 2;
    worldMapState.vfunc9();
    ((WorldMap*)this)->ForScript_OpenPrimaryWorldMap();
}
