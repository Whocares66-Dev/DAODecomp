#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_VirtualMachine;

class GameObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v0A(); virtual void v0B(); virtual void v0C(); virtual void v0D(); virtual void v0E();
    virtual void v0F(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v1A(); virtual void v1B(); virtual void v1C(); virtual void v1D();
    virtual void v1E(); virtual void v1F(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B(); virtual void v2C();
    virtual void v2D(); virtual void v2E(); virtual void v2F(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v3A(); virtual void v3B();
    virtual void v3C(); virtual void v3D(); virtual void v3E(); virtual void v3F(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v4A();
    virtual void v4B(); virtual void v4C(); virtual void v4D(); virtual void v4E(); virtual void v4F();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v5A();
    virtual void SetImmortal(int value);
};

class CClientExoApp {
public:
    GameObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace Stub {
    bool ReturnFalse();
}

class ClientScriptCommand {
public:
    int ENGINE_SETIMMORTAL(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7B10
int ClientScriptCommand::ENGINE_SETIMMORTAL(int commandId, int argumentCount)
{
    unsigned int obj;
    int val;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&val) == 0)
        return -0x27f;
    GameObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        Stub::ReturnFalse();
        o->SetImmortal(val);
    }
    return 0;
}
