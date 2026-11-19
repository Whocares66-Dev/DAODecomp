#include <windows.h>

class CCCreatureStats {
public:
    void AddModifier(unsigned int id, float value, int a3);
};

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CGameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CGameObject* vf10();
    int pad0[0x1f0];
    SmartData::Attribute attr7c4;
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class CClientExoApp {
public:
    int pad0[0x33];
    CGameObjectArray* stubObject;
};

class CDataArrays {
public:
    virtual ~CDataArrays() {}
    int pad0[8];
    int field24;
    int GetInteger(unsigned int index);
    float GetFloat(unsigned int index);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern bool DAT_00B59409;

class ScriptCommand {
public:
    int ApplyOrRemoveEffectModifyProperty(int flag, int);
    int unk0;
    int mode;
    int unk8;
};

// FUNCTION: 0x0066B3C0
int ScriptCommand::ApplyOrRemoveEffectModifyProperty(int flag, int)
{
    CDataArrays* arr;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (int*)&arr) == 0)
        return -639;
    if (arr != 0 && (arr->field24 == 0x3f4 || arr->field24 == 0x422)) {
        CGameObject* obj = 0;
        CGameObjectArray* objs = g_clientExoApp->stubObject;
        bool ok = objs->GetGameObject(unk8, (int*)&obj);
        if (ok == DAT_00B59409 && obj != 0) {
            CGameObject* o = obj->vf10();
            if (o != 0) {
                CCCreatureStats* cs = o->attr7c4.Get();
                if (cs != 0) {
                    int id = arr->GetInteger(0);
                    int id1 = arr->GetInteger(1);
                    int id2 = arr->GetInteger(2);
                    float f0 = arr->GetFloat(0);
                    float f1 = arr->GetFloat(1);
                    float f2 = arr->GetFloat(2);
                    if (flag == 0x357) {
                        f0 = -f0;
                        f1 = -f1;
                        f2 = -f2;
                    }
                    if (id == -1000) {
                        cs->AddModifier(1, f0, 1);
                        cs->AddModifier(2, f0, 1);
                        cs->AddModifier(3, f0, 1);
                        cs->AddModifier(4, f0, 1);
                        cs->AddModifier(5, f0, 1);
                        cs->AddModifier(6, f0, 1);
                    } else {
                        cs->AddModifier(id, f0, 1);
                    }
                    if (id1 != 0) {
                        if (id1 == -1000) {
                            cs->AddModifier(1, f1, 1);
                            cs->AddModifier(2, f1, 1);
                            cs->AddModifier(3, f1, 1);
                            cs->AddModifier(4, f1, 1);
                            cs->AddModifier(5, f1, 1);
                            cs->AddModifier(6, f1, 1);
                        } else {
                            cs->AddModifier(id1, f1, 1);
                        }
                        if (id2 != 0) {
                            if (id2 == -1000) {
                                cs->AddModifier(1, f2, 1);
                                cs->AddModifier(2, f2, 1);
                                cs->AddModifier(3, f2, 1);
                                cs->AddModifier(4, f2, 1);
                                cs->AddModifier(5, f2, 1);
                                cs->AddModifier(6, f2, 1);
                            } else {
                                cs->AddModifier(id2, f2, 1);
                            }
                        }
                    }
                    delete arr;
                }
            }
        }
    }
    return 0;
}
