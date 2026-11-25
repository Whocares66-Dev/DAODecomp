#include "CCItem.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include "SmartData/Attribute.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "ScriptArray.h"

// out of line in the exe (0x006F1340)
template<> void std::vector<unsigned int>::push_back(const unsigned int& value);
class CPlaceable { public: char pad[0x678]; SmartData::Attribute<ItemContainer*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory; };
extern CClientExoApp* g_clientExoApp;
extern unsigned char DAT_00B593FC; extern unsigned char DAT_00B59400;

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





