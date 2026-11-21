// Candidate for 0x0068BF90 CCArea::AddObject.

class CRoom;
class CCreature;
void* operator_new(unsigned int size);
class CCPlayer;
class AIMaster;
class CGameObjectArray;

class Core {
public:
    template<class T> __declspec(noalias) bool VectorContains(T* value);
};


#include "CGameObject.h"

class CCObject {
public:
    void SetRoom(CRoom* r);
};

namespace std { class wstring { public: wstring(); void operator=(const wstring&); int pad[7]; }; }
class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
};
class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    static void InitStaticOnce();
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

class CCPlayer {
public:
    CCreature* GetControlledCreature();
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

struct CClientExoApp {
    char pad0[0xcc];
    CGameObjectArray* stubObject;
    CCPlayer* player;
    char pad1[0x1ac - 0xd4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;
extern unsigned char DAT_00B59409;

class CCArea {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    char pad1[0x690 - 0x14];
    Core objectIds;

    int IsEventTypeEnabled(int eventType);
    void RemoveObject(unsigned int id);
    void AddToObjectLists(unsigned int id);
    void SetCurrent(bool current);
    int RoomAt(void* point);
    int AddObject(unsigned int id, int flag);
};

struct Guard {
    Guard() {}
    ~Guard() {}
};

// FUNCTION: 0x0068BF90
int CCArea::AddObject(unsigned int id, int flag)
{
    CGameObject* obj;
    CGameObjectArray* array = g_clientExoApp->stubObject;
    unsigned int objectId = id;
    if (array->GetGameObject(objectId, (int*)&obj) != DAT_00B59409) {
        return 0;
    }
    if (objectIds.VectorContains(&id)) {
        RemoveObject(objectId);
    }
    AddToObjectLists(objectId);
    if (obj->vf10() != 0) {
        CCPlayer* player = g_clientExoApp->player;
        if (player != 0 && player->GetControlledCreature() != 0) {
            CCreature* cr = player->GetControlledCreature();
            if (((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)cr + 4))->Get() == (int)objectId) {
                if (flag == 1 && IsEventTypeEnabled(8) == 1) {
                    CScriptEvent* ev = new CScriptEvent;
                    ev->type = 8;
                    ev->creator = objectId;
                    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, objectId, attr4.Get(), 10, (int)ev);
                }
                SetCurrent(true);
            }
        }
    }
    CRoom* r = (CRoom*)RoomAt((char*)obj->vf18() + 0x120);
    if (r != 0) {
        ((CCObject*)obj->vf18())->SetRoom(r);
    }
    return 1;
}




