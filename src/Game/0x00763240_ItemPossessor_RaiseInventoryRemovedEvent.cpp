#include <windows.h>

extern unsigned int g_inventoryFlags;

class CCObject {
public:
    int IsEventEnabled(unsigned int key);
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, unsigned int a3, unsigned int a4, int a5, void* a6);
    void DeliverNow(unsigned int a, unsigned int b, int c, void* d);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class Stub {
public:
    char GetByte_0xC();
};

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CDataArrays {
public:
    char pad0[0x20];
    void SetObject(int idx, void* obj);
    void SetInteger(int idx, int value);
    void SetFlag(int idx, int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned int creator;
    char pad1[0x28];
};

class ItemPossessor {
public:
    virtual ~ItemPossessor();
    virtual void * FindItemByTag(void*tag) = 0;
    virtual void * TakeItemsByTag(void*outRecord, void*tag, int count);
    virtual int CountItemsByTag(void*tag);
    virtual void SendInventoryFullTelemetry(bool *added);
    virtual int unk14() = 0;
    virtual void * GetItemLocation() = 0;
    virtual void OnItemAdded(void*item);
    virtual void OnItemRemoved(void*item);
    void RaiseInventoryRemovedEvent(void*item);
};

// FUNCTION: 0x00763240
void ItemPossessor::RaiseInventoryRemovedEvent(void* item)
{
    if (g_inventoryFlags & 2)
        return;
    unsigned int id = (unsigned int)unk14();
    CCObject* obj = (CCObject*)g_clientExoApp->GetObjectById(id);
    if (obj == 0)
        return;
    if (obj->IsEventEnabled(7) != 1)
        return;
    if (((Stub*)((char*)item + 0x5d0))->GetByte_0xC())
        return;
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 7;
    ev->creator = id;
    ev->SetObject(0, ((SmartData::Attribute*)((char*)item + 4))->Get());
    ev->SetFlag(0, (g_inventoryFlags >> 5) & 1);
    if ((g_inventoryFlags & 0x400) == 0) {
        ev->SetInteger(0, 0);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, id, id, 10, ev);
        return;
    }
    ev->SetInteger(0, 1);
    g_clientExoApp->aiMaster->DeliverNow(id, id, 10, ev);
}
