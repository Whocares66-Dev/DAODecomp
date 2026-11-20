class CDataArrays {
public:
    int GetObject(unsigned int index);
    int GetFlag(unsigned int index);
    void SetFlag(unsigned int index, int value);
};

class CScriptEvent {
public:
    CScriptEvent(CDataArrays *dataArrays);
    int pad0[8];
    int field20;
    int field24;
    int pad1[0xa];
};

class CCObject {
public:
    int ForScript_IsDead();
    void RunEventScript(CScriptEvent **ev);
};

class CClientExoApp {
public:
    CCObject *GetObjectById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
};

class CSSubActionHandler {
public:
    int Talk(SubAction *subAction, void *owner);
};

// FUNCTION: 0x007A3700
int CSSubActionHandler::Talk(SubAction *subAction, void *owner)
{
    int id = subAction->arrays->GetObject(0);
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        if (!obj->ForScript_IsDead()) {
            if (subAction->arrays->GetFlag(0) == 0) {
                subAction->arrays->SetFlag(0, 1);
                return 0;
            }
            CDataArrays *arrays;
            CScriptEvent *ev = new CScriptEvent(arrays = subAction->arrays);
            ev->field20 = 0x12;
            ev->field24 = ((SmartData::Attribute *)((char *)owner + 4))->Get();
            obj->RunEventScript(&ev);
            return 1;
        }
    }
    return -1;
}
