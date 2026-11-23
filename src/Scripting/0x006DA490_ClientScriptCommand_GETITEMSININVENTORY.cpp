#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#include "CGameObject.h"  // verified class header (tools/adopt.py)
// Isolate the header's minimal vector declarations from the VC8 library.
#define vector ScriptArrayVector
#define _interlockedbittestandset script_array_bittestandset
#define _interlockedbittestandreset script_array_bittestandreset
#include "ScriptArray.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#undef vector
namespace std {
template<> class vector<int> { public: vector(unsigned int); ~vector() { _Tidy(); } void _Tidy() throw(); void push_back(const int&); int pad[4]; };
}
class CCItem { public: char pad[0xb8]; ECBase::ECString tag; char pad2[0x464-0xd4]; unsigned short type; };
class CCCreature { public: char pad[0xbe0]; SmartData::Attribute<ItemContainer*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory; SmartData::Attribute<ItemContainer*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> equipment; };
class CPlaceable { public: char pad[0x678]; SmartData::Attribute<ItemContainer*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory; };
class CClientExoApp { public: CGameObject* GetGameObjectById(int); }; extern CClientExoApp* g_clientExoApp;

class CVirtualMachine { public: int StackPopObject(int*); int StackPopInteger(int*); int StackPopString(ECBase::ECString*); int StackPushArray(ScriptArray*); }; extern CVirtualMachine* g_VirtualMachine;
extern unsigned char DAT_00B593FC; extern unsigned char DAT_00B59400;
class ClientScriptCommand { public: int GETITEMSININVENTORY(int,int); };
#pragma strict_gs_check(on)
// FUNCTION: 0x006DA490
int ClientScriptCommand::GETITEMSININVENTORY(int commandId,int argumentCount) {
 std::vector<int> items(0); int filter=0; int mode=1; ECBase::ECString tag; int object=-1;
 if (!g_VirtualMachine->StackPopObject(&object)) return -0x27f;
 if (!g_VirtualMachine->StackPopInteger(&mode)) return -0x27f;
 if (!g_VirtualMachine->StackPopInteger(&filter)) return -0x27f;
 if (!g_VirtualMachine->StackPopString(&tag)) return -0x27f;
 CGameObject* obj=g_clientExoApp->GetGameObjectById(object);
 if(obj) {
  if(obj->objectType==DAT_00B593FC) {
   CCCreature* creature=(CCCreature*)obj->vf10();
   if(creature && creature->inventory.Get()) {
    if(mode>0) {
     ItemIteratorHandle it((ItemContainer*)creature->inventory.Get());
     for (;;) {
      if (!(it.handle ? (unsigned char)((ItemIteratorImpl*)it.handle)->IsValid() : false)) break;
      if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
       if ((!filter || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->type==filter) && (!tag.size() || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tag == *(ECBase::ECString*)&tag)) {
        int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id);
       }
      }
      if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
     }
    }
    if(mode!=2) {
     ItemIteratorHandle it((ItemContainer*)creature->equipment.Get());
     for (;;) {
      if (!(it.handle ? (unsigned char)((ItemIteratorImpl*)it.handle)->IsValid() : false)) break;
      if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
       if ((!filter || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->type==filter) && (!tag.size() || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tag == *(ECBase::ECString*)&tag)) {
        int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id);
       }
      }
      if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
     }
    }
   }
  } else if(obj->objectType==DAT_00B59400) {
   CPlaceable* placeable=(CPlaceable*)obj->vf24();
   if(placeable && placeable->inventory.Get()) {
    ItemIteratorHandle it((ItemContainer*)placeable->inventory.Get());
    for (;;) {
      if (!(it.handle ? (unsigned char)((ItemIteratorImpl*)it.handle)->IsValid() : false)) break;
     if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) { int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id); }
     if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
    }
   }
  }
 }
 ScriptArray* arr=new ScriptArray((std::ScriptArrayVector<int>*)&items);
 if(!g_VirtualMachine->StackPushArray(arr)) return -0x27e;
 delete arr; return 0;
}





