#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "CClientExoApp.h"
#include "ECBase/ECString.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "CCItem.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "ScriptArray.h"
#include "EffectsHolder.h"
#include "CGameObject.h"

template<> std::vector<void*>::size_type std::vector<void*>::size() const;

class Orders {
public:
    void UseObject(int a, int b, void* obj);
};

class GameModeController {
public:
    char pad0[0xac];
    Orders* orders;
};

namespace SmartData {
class Token {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28(ECBase::ECString* s);
};

class TokenManager {
public:
    static TokenManager* Get();
    Token* Find(ECBase::ECString* name, int flag);
};
}

class CRoom {
public:
    char pad[0x100];
    int visibility;
};

class CCArea {
public:
    CRoom* GetRoomById(int roomId);
};

class CCModule {
public:
    int pad0[0x127];
    unsigned char unk49C;
};

class GUISystem {
public:
    virtual void vslot00(); virtual void vslot04(); virtual void vslot08(); virtual void vslot0C();
    virtual void vslot10(); virtual void vslot14(); virtual void vslot18(); virtual void vslot1C();
    virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vslot2C();
    virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vslot3C();
    virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vslot4C();
    virtual void vslot50(); virtual void vslot54(); virtual void vslot58(); virtual void vslot5C();
    virtual void vslot60(); virtual void vslot64(); virtual void vslot68(); virtual void vslot6C();
    virtual void vslot70(); virtual void vslot74(); virtual void vslot78(); virtual void vslot7C();
    virtual void vslot80(); virtual void vslot84(); virtual void vslot88(); virtual void vslot8C();
    virtual void vslot90(); virtual void vslot94(); virtual void vslot98(); virtual void vslot9C();
    virtual void vslotA0(); virtual void vslotA4(); virtual void vslotA8(); virtual void vslotAC();
    virtual void vslotB0(); virtual void vslotB4(); virtual void vslotB8(); virtual void vslotBC();
    virtual void vslotC0(); virtual void vslotC4(); virtual void vslotC8(); virtual void vslotCC();
    virtual void vslotD0(); virtual void vslotD4(); virtual void vslotD8(); virtual void vslotDC();
    virtual void vslotE0(); virtual void vslotE4(); virtual void vslotE8(); virtual void vslotEC();
    virtual void vslotF0(); virtual void vslotF4(); virtual void vslotF8(); virtual void vslotFC();
    virtual void vslot100(); virtual void vslot104(); virtual void vslot108(); virtual void vslot10C();
    virtual void vslot110(); virtual void vslot114(); virtual void vslot118(); virtual void vslot11C();
    virtual void vslot120(); virtual void vslot124(); virtual void vslot128(); virtual void vslot12C();
    virtual void vslot130(); virtual void vslot134(); virtual void vslot138(); virtual void vslot13C();
    virtual void CallFunction(ECBase::ECString* a, ECBase::ECString* b, ECBase::ECString* c);
};


extern CClientExoApp* g_clientExoApp;

// Supply out-of-line string members omitted by the verified facade; layout is unchanged.
#define pad0 pad0; wstring(); wstring(const char*); wstring& operator=(const wstring&)
// Permit uninitialized keys before their explicit wstring initialization.
#define ScriptVariableKey(...) ScriptVariableKey(__VA_ARGS__); __forceinline ScriptVariableKey() {}
#undef ScriptVariableKey
struct LocalString {
    char storage[28];
    __forceinline LocalString() { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(); }
    __forceinline LocalString(const char* s) { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(s); }
    __forceinline ~LocalString() { ((ECBase::ECString*)storage)->~ECString(); }
    __forceinline ECBase::ECString* operator&() { return (ECBase::ECString*)storage; }
    __forceinline LocalString& operator=(const ECBase::ECString& other) { *(ECBase::ECString*)storage = other; return *this; }
};

class GameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual char* vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual char* vslot18();
    virtual char* vslot1C();
    int unk04[4];
    unsigned char type;
};

// out of line in the exe (0x006F1340)
template<> void std::vector<unsigned int>::push_back(const unsigned int& value);
class CPlaceable { public: char pad[0x678]; SmartData::Attribute<ItemContainer*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory; };
extern CClientExoApp* g_clientExoApp;
extern unsigned char DAT_00B593FC; extern unsigned char DAT_00B59400;

// From src/Scripting/0x006D41A0_ClientScriptCommand_PERFORMUSEOBJECT.cpp
// FUNCTION: 0x006D41A0
int ClientScriptCommand::PERFORMUSEOBJECT(int id, int nArgs)
{
    int a;
    int b;
    if (g_VirtualMachine->StackPopObject(&a) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&b) == 0)
        return -0x27f;
    if (g_clientExoApp->gameModeController != 0) {
        void* obj = g_clientExoApp->GetObjectById((unsigned int)b);
        if (obj != 0) {
            Orders* o = g_clientExoApp->gameModeController->orders;
            typedef void* (__thiscall *Fn)(void*, int);
            void* vt = *(void**)obj;
            void* r = ((Fn)((void**)vt)[64])(obj, 0);
            o->UseObject(a, b, r);
        }
    }
    return 0;
}

// From src/Scripting/0x006D49F0_ClientScriptCommand_SETINTTOKEN.cpp
// FUNCTION: 0x006D49F0
int ClientScriptCommand::SETINTTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    int ok = 0;
    int value;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return -0x27f;
    SmartData::Token* token = SmartData::TokenManager::Get()->Find(&name, 0);
    if (token != 0) {
        ECBase::ECString text;
        ECBase::ECString::Format(&text, (unsigned short*)L"%d", value);
        token->vslot28(&text);
        ok = 1;
    }
    if (g_VirtualMachine->StackPushInteger(ok) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D5B50_ClientScriptCommand_GETROOMVISIBILITY.cpp
// FUNCTION: 0x006D5B50
int ClientScriptCommand::GETROOMVISIBILITY(int commandId, int argumentCount)
{
    int roomId;
    int value = -1;
    if (g_VirtualMachine->StackPopInteger(&roomId) == 0)
        return -0x27f;
    unsigned int creatureId = g_clientExoApp->GetControlledCreatureId();
    CCArea* area = g_clientExoApp->GetAreaById(creatureId);
    if (area != 0) {
        CRoom* room = area->GetRoomById(roomId);
        if (room != 0)
            value = room->visibility;
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D5CF0_ClientScriptCommand_GETISLEVELLOADED.cpp
// FUNCTION: 0x006D5CF0
int ClientScriptCommand::GETISLEVELLOADED(int commandId, int argumentCount)
{
    int v = 0;
    if (g_clientExoApp != 0) {
        if (g_clientExoApp->GetModule() != 0) {
            v = g_clientExoApp->GetModule()->unk49C;
        }
    }
    int r = g_VirtualMachine->StackPushInteger(v);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D60D0_ClientScriptCommand_GUICALLFUNCTION.cpp
// FUNCTION: 0x006D60D0
int ClientScriptCommand::GUICALLFUNCTION(int commandId, int argumentCount)
{
    ECBase::ECString a;
    ECBase::ECString b;
    ECBase::ECString c;
    if (g_VirtualMachine->StackPopString(&a) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&b) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&c) == 0)
        return -0x27f;
    GUISystem* gs = (GUISystem *)(g_clientExoApp->guiSystem);
    if (gs != 0)
        gs->CallFunction(&a, &b, &c);
    return 0;
}

// From src/Scripting/0x006D6210_ClientScriptCommand_GETLOCALSTRING.cpp
// FUNCTION: 0x006D6210
int ClientScriptCommand::GETLOCALSTRING(int commandId, int argumentCount)
{
    struct { union { float fval; int keyStorage[2]; }; int objectId; } locals;
    LocalString name;
    int ival = 0;
    locals.fval = 0.0f;
    LocalString result("");
    if (!g_VirtualMachine->StackPopObject(&locals.objectId)) return -0x27f;
    if (!g_VirtualMachine->StackPopString(&name)) return -0x27f;
    ScriptVariableTable* backend = 0;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(locals.objectId);
    if (obj != 0) {
        if (obj->type == 4) { char* p = obj->vslot08(); backend = (ScriptVariableTable*)(p + 0x260); }
        else if (obj->type == 3) { char* p = obj->vslot1C(); backend = (ScriptVariableTable*)(p + 0x394); }
        else if (obj->vslot18() != 0) { char* p = obj->vslot18(); backend = (ScriptVariableTable*)(p + 0x2e0); }
    }
    if (commandId == 0x59) {
        if (backend != 0) {
            ScriptVariableKey& key = *(ScriptVariableKey*)locals.keyStorage;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            ival = backend->ForScript_GetLocalInt(&key);
        }
        if (g_VirtualMachine->StackPushInteger(ival) == 0) return -0x27e;
    } else if (commandId == 0x5b) {
        if (backend != 0) {
            ScriptVariableKey& key = *(ScriptVariableKey*)locals.keyStorage;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            locals.fval = backend->ForScript_GetLocalFloat(&key);
        }
        if (g_VirtualMachine->StackPushFloat(locals.fval) == 0) return -0x27e;
    } else {
        if (backend != 0) {
            ScriptVariableKey& key = *(ScriptVariableKey*)locals.keyStorage;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            result = backend->ForScript_GetLocalString(&key);
        }
        if (g_VirtualMachine->StackPushString(&result) == 0) return -0x27e;
    }
    return 0;
}

// From src/Scripting/0x006DA490_ClientScriptCommand_GETITEMSININVENTORY.cpp
// FUNCTION: 0x006DA490
int ClientScriptCommand::GETITEMSININVENTORY(int commandId,int argumentCount) {
 ECBase::ECDynArray<unsigned int> items; int filter=0; int mode=1; ECBase::ECString tag; int object=-1;
 if (!g_VirtualMachine->StackPopObject(&object)) return -0x27f;
 if (!g_VirtualMachine->StackPopInteger(&mode)) return -0x27f;
 if (!g_VirtualMachine->StackPopInteger(&filter)) return -0x27f;
 if (!g_VirtualMachine->StackPopString(&tag)) return -0x27f;
 CGameObject* obj=g_clientExoApp->GetGameObjectById(object);
 if(obj) {
  if(obj->objectType==DAT_00B593FC) {
   CCCreature* creature=(CCCreature*)obj->GetCreature();
   if(creature && creature->equipment.Get()) {
    if(mode>0) {
     ItemIteratorHandle it((ItemContainer*)creature->equipment.Get());
     for (;;) {
      if (!(it.handle ? (unsigned char)((ItemIteratorImpl*)it.handle)->IsValid() : false)) break;
      if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
       if ((!filter || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->baseItemRow==filter) && (!tag.size() || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tagText == *(ECBase::ECString*)&tag)) {
        unsigned int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id);
       }
      }
      if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
     }
    }
    if(mode!=2) {
     ItemIteratorHandle it((ItemContainer*)creature->inventory.Get());
     for (;;) {
      if (!(it.handle ? (unsigned char)((ItemIteratorImpl*)it.handle)->IsValid() : false)) break;
      if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
       if ((!filter || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->baseItemRow==filter) && (!tag.size() || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tagText == *(ECBase::ECString*)&tag)) {
        unsigned int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id);
       }
      }
      if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
     }
    }
   }
  } else if(obj->objectType==DAT_00B59400) {
   CPlaceable* placeable=(CPlaceable*)obj->AsPlaceable();
   if(placeable && placeable->inventory.Get()) {
    ItemIteratorHandle it((ItemContainer*)placeable->inventory.Get());
    for (;;) {
      if (!(it.handle ? (unsigned char)((ItemIteratorImpl*)it.handle)->IsValid() : false)) break;
     if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) { unsigned int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id); }
     if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
    }
   }
  }
 }
 ScriptArray* arr=new ScriptArray(&items);
 if(!g_VirtualMachine->StackPushArray(arr)) return -0x27e;
 delete arr; return 0;
}

// From src/Scripting/0x006DB1F0_ClientScriptCommand_GETEFFECTS.cpp
// FUNCTION: 0x006DB1F0
int ClientScriptCommand::GETEFFECTS(int effectType, int argc)
{
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int type;
    if (g_VirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    int flag;
    if (g_VirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    if (flag == -1)
        flag = 0;
    int creator = -1;
    if (argc > 3) {
        if (g_VirtualMachine->StackPopObject(&creator) == 0)
            return -639;
    }
    int durationType = 0;
    if (argc > 4) {
        if (g_VirtualMachine->StackPopInteger(&durationType) == 0)
            return -639;
    }
    int effectId = -1;
    if (argc > 5) {
        if (g_VirtualMachine->StackPopInteger(&effectId) == 0)
            return -639;
    }
    CGameObject* go = g_clientExoApp->GetGameObjectById(obj);
    EffectsHolder* holder = 0;
    if (go != 0)
        holder = (EffectsHolder*)go->AsEffectsHolder();
    ScriptArray::StructureArray* vec = new ScriptArray::StructureArray();
    if (holder != 0)
        holder->CollectMatchingEffects(vec, type, creator, flag, effectId, durationType);
    if (effectType == 0x49) {
        ScriptArray* arr = new ScriptArray(3, vec);
        if (g_VirtualMachine->StackPushArray(arr) == 0)
            return -638;
        delete arr;
    } else if (effectType == 0x4a) {
        unsigned int n = vec->size();
        int r = 0u < n;
        if (g_VirtualMachine->StackPushInteger(r) == 0)
            return -638;
    }
    delete vec;
    return 0;
}
