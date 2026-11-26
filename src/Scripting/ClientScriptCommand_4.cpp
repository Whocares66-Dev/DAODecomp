#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "CClientExoApp.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "Stub.h"
#include <vector>
#include "CCModule.h"
#include "CCParty.h"
#include "CCObject.h"
#include "CCArea.h"
#include "CScriptLocation.h"
#include "ScriptArray.h"
#include <new>
#include <xmmintrin.h>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

class CCArea;
template<> void* ECBase::ECDynArray<unsigned int>::At(unsigned int n);
template<> void std::vector<unsigned int>::resize(size_type newSize);
extern CClientExoApp* g_clientExoApp;

class CCParty;
class Orders {
public:
    void Attack(int targetId, void* target);
};

class GameModeController {
public:
    int pad0[0x2b];
    Orders* orders;
};

// Supply the two out-of-line string constructors used here, which the
// verified header omits, without changing its data members or layout.
#define pad0 pad0; wstring(); wstring(const char*)

// Retain the original character-buffer stack protection with the real type.
class LocalString : public ECBase::ECString {
    char stackProtection[0];
public:
    __forceinline LocalString() : ECBase::ECString() {}
    __forceinline LocalString(const char* text) : ECBase::ECString(text) {}
    __forceinline ECBase::ECString& get() { return *this; }
};




class GameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual int vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual int vslot18();
    virtual int vslot1C();
    int pad[4];
    unsigned char type;
};





__forceinline ScriptVariableTable* TableAt(int base, int offset) { return (ScriptVariableTable*)(base + offset); }

// From src/Scripting/0x006D4420_ClientScriptCommand_PERFORMATTACK.cpp
// FUNCTION: 0x006D4420
int ClientScriptCommand::PERFORMATTACK(int commandId, int argumentCount)
{
    void* target;
    if (g_VirtualMachine->StackPopObject((int *)&target) == 0)
        return -0x27f;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    if (gmc != 0) {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        gmc->orders->Attack(id, target);
    }
    return 0;
}

// From src/Scripting/0x006D6500_ClientScriptCommand_SETLOCALSTRING.cpp
// FUNCTION: 0x006D6500
int ClientScriptCommand::SETLOCALSTRING(int commandId, int argumentCount)
{
    LocalString name;
    float f = 0.0f;
    int intVal = 0;
    int objId;
    LocalString value("");

    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&name.get()) == 0)
        return -0x27f;
    if (commandId == 0x5a) {
        if (g_VirtualMachine->StackPopInteger(&intVal) == 0)
            return -0x27f;
    }
    else if (commandId == 0x5c) {
        if (g_VirtualMachine->StackPopFloat(&f) == 0)
            return -0x27f;
    }
    else {
        if (g_VirtualMachine->StackPopString(&value.get()) == 0)
            return -0x27f;
    }

    ScriptVariableTable* backend = 0;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->type == 4) {
            backend = TableAt(obj->vslot08(), 0x260);
        }
        else if (obj->type == 3) {
            backend = TableAt(obj->vslot1C(), 0x394);
        }
        else if (obj->vslot18() != 0) {
            backend = TableAt(obj->vslot18(), 0x2e0);
        }
    }

    if (commandId == 0x5a) {
        if (backend != 0) {
            unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
            key.ScriptVariableKey_wstring(((Stub*)g_VirtualMachine)->GetDword_0x0(), &name.get(), 1);
            backend->ForScript_SetLocalInt(&key, intVal, 1, true);
        }
    }
    else if (commandId == 0x5c) {
        if (backend != 0) {
            unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
            key.ScriptVariableKey_wstring(((Stub*)g_VirtualMachine)->GetDword_0x0(), &name.get(), 1);
            backend->ForScript_SetLocalFloat(&key, f, 1, true);
        }
    }
    else if (backend != 0) {
        unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
        key.ScriptVariableKey_wstring(((Stub*)g_VirtualMachine)->GetDword_0x0(), &name.get(), 1);
        backend->ForScript_SetLocalString(&key, &value.get(), 1, true);
    }
    return 0;
}

// From src/Scripting/0x006D84E0_ClientScriptCommand_ISCAMPAIGNLOADED.cpp
// FUNCTION: 0x006D84E0
int ClientScriptCommand::ISCAMPAIGNLOADED(int commandId, int argumentCount)
{
    int result = 0;
    if (g_clientExoApp->GetModule() != 0) {
        if (g_clientExoApp->GetModule()->CurrentArea() != 0) {
            CCParty* party = g_clientExoApp->GetParty();
            if (!party->activePartyIds.empty())
                result = 1;
        }
    }
    int ok = g_VirtualMachine->StackPushInteger(result);
    return ok != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006DAB80_ClientScriptCommand_GETNEARESTOBJECTBYTAG.cpp
// FUNCTION: 0x006DAB80
int ClientScriptCommand::GETNEARESTOBJECTBYTAG(int commandId, int argumentCount)
{
 int object = -1;
 ECBase::ECString tag;
 int type = -1;
 int filter = 0;
 ECBase::ECDynArray<unsigned int> objects;
 ECBase::ECDynArray<unsigned int> ids;
 Vector3f position;
 CScriptLocation* location = 0;
 if (commandId == 0x96 || commandId == 0x95 || commandId == 0x97 || commandId == 0x98) {
  if (!g_VirtualMachine->StackPopObject(&object)) return -0x27f;
 } else if (commandId == 0x99) {
  location = new CScriptLocation;
  if (!g_VirtualMachine->StackPopEngineStructure(1,(void **)(int*)&location)) return -0x27f;
 }
 if (commandId == 0x95) { if (!g_VirtualMachine->StackPopString(&tag)) return -0x27f; }
 else if (commandId == 0x97) { if (!g_VirtualMachine->StackPopInteger(&type)) return -0x27f; }
 else if (commandId == 0x98) { if (!g_VirtualMachine->StackPopInteger(&filter)) return -0x27f; }
 int mask;
 int count;
 if (!g_VirtualMachine->StackPopInteger(&mask)) return -0x27f;
 if (!g_VirtualMachine->StackPopInteger(&count)) return -0x27f;
 if (count <= 0) count = 1;
 if (commandId == 0x96 || commandId == 0x95 || commandId == 0x97 || commandId == 0x98) {
  int a = 0;
  if (!g_VirtualMachine->StackPopInteger(&a)) return -0x27f;
  int b = 0;
  if (!g_VirtualMachine->StackPopInteger(&b)) return -0x27f;
  int c = 0;
  if ((commandId == 0x96 && argumentCount > 5) || argumentCount > 6)
   if (!g_VirtualMachine->StackPopInteger(&c)) return -0x27f;
  CCObject* obj = g_clientExoApp->GetObjectById(object);
  if (obj) { CCArea* area = obj->Area(); if (area) objects = area->GetNearestObjects(obj,mask,count,&tag,type,filter,a,b,c); }
 } else if (commandId == 0x99) {
  CClientExoApp* app = g_clientExoApp;
  __declspec(align(16)) struct { float x,y,z,w; } tmp;
  tmp.x = location->position.x; tmp.y = location->position.y; tmp.z = location->position.z;
  _mm_store_ps(&position.x, _mm_load_ps(&tmp.x));
  int areaId = location->area;
  CCArea* area = (CCArea *)(app->GetGameObjectById(areaId));
  if (area) objects = area->GetNearestObjectsToLocation((Vector3*)&position,mask,count);
 }
 int size = objects.size();
 int n;
 if (size < count) {
  size = objects.size();
  n = size;
 } else {
  n = count;
 }
 ids.resize(n);
 for (int i = 0; i < n; ++i) *(unsigned int*)ids.At(i) = *(unsigned int*)objects.At(i);
 ScriptArray* result = new ScriptArray(&ids);
 if (!g_VirtualMachine->StackPushArray(result)) return -0x27e;
 if (result) delete result;
 if (location) { CScriptLocation* p = location; ((Stub*)p)->NoOp(); delete p; location = 0; }
 return 0;
}
