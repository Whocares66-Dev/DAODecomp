#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)
#include "CClientExoApp.h"
#include "ECBase/ECString.h"
#include "Command.h"  // verified class header (tools/adopt.py)

namespace Messages {
    bool Send(void* param_1, void* param_2);
}


class ScriptBackend {
public:
    int pad0[1];
    void ForScript_OpenFadeMap();
};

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






class WorldMap {
public:
    int pad0[0x78 / 4];
    CScriptTarget target;
    void RefreshPlayerPins();
    void ForScript_SetWorldMapSecondary(int id);
};

class CScriptEvent {
public:
    int pad0;
    void* dataPtr[7];
    int type;
    unsigned creator;
    unsigned target;
    ECBase::ECString ownScript;
    void* resourceNames;
    void* attachedPointers;

    CScriptEvent& operator=(const CScriptEvent& source);
};

class ScriptVariableTable {
public:
    void* FindVariable(const void* key, unsigned char variableType);
    void* ForScript_GetLocalCommand(const void* key);
};

// From src/Scripting/0x007000A0_ScriptBackend_ForScript_OpenFadeMap.cpp
// FUNCTION: 0x007000A0
void ScriptBackend::ForScript_OpenFadeMap()
{
    SetFullScreenGUIMessage msg(L"FadeMap");
    void* mode = g_clientExoApp->gameModeController;
    Messages::Send(&msg, mode);
}

// From src/Scripting/0x00700DB0_WorldMap_ForScript_SetWorldMapSecondary.cpp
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

// From src/Scripting/0x00702650_CScriptEvent_operator.cpp
// FUNCTION: 0x00702650
CScriptEvent& CScriptEvent::operator=(const CScriptEvent& source)
{
    dataPtr[0] = source.dataPtr[0];
    dataPtr[1] = source.dataPtr[1];
    dataPtr[2] = source.dataPtr[2];
    dataPtr[3] = source.dataPtr[3];
    dataPtr[4] = source.dataPtr[4];
    dataPtr[5] = source.dataPtr[5];
    dataPtr[6] = source.dataPtr[6];
    type = source.type;
    creator = source.creator;
    target = source.target;
    ownScript = source.ownScript;
    resourceNames = source.resourceNames;
    attachedPointers = source.attachedPointers;
    return *this;
}

// From src/Scripting/0x00703170_ScriptVariableTable_ForScript_GetLocalCommand.cpp
// FUNCTION: 0x00703170
void* ScriptVariableTable::ForScript_GetLocalCommand(const void* key)
{
    Command* result = 0;
    void* entry = FindVariable(key, 9);
    if (entry != 0) {
        result = new Command(*(Command*)*(void**)((char*)entry + 0xc));
    }
    return result;
}
