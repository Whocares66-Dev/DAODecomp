#include "ItemIteratorHandle.h"
#define vector ScriptVector
#include "ScriptArray.h"
#undef vector
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "ItemIteratorImpl.h"  // verified class header (tools/adopt.py)
#define wstring HeaderWideString
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#undef wstring
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "CGameObject.h"  // verified class header (tools/adopt.py)
namespace std {
// Preserve the out-of-line game string entry points using the verified layout.
class wstring : public basic_string<wchar_t> { public: wstring(); ~wstring(); };
template<> class vector<int> { public: vector(unsigned int); ~vector() { _Tidy(); } void _Tidy() throw(); void push_back(const int&); int pad[4]; };
}
class CCItem { public: char pad[0xb8]; ECBase::ECString tag; char pad2[0x464-0xb8-sizeof(ECBase::ECString)]; unsigned short type; };
namespace SmartData { template<> class Attribute<ItemContainer*, NoMemberLookup, InternalStorage, ObserverNotification> { public: ItemContainer* Get(); char pad[16]; }; }
typedef SmartData::Attribute<ItemContainer*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ContainerAttribute;
class CCCreature { public: char pad[0xbe0]; ContainerAttribute inventory; ContainerAttribute equipment; };
class CPlaceable { public: char pad[0x678]; ContainerAttribute inventory; };
class Store { public: char pad[0x444]; ContainerAttribute inventory; };
class CClientExoApp { public: CGameObject* GetGameObjectById(int); }; extern CClientExoApp* g_clientExoApp;

class CVirtualMachine { public: int StackPopObject(int*); int StackPopInteger(int*); int StackPopString(std::wstring*); int StackPushArray(ScriptArray*); }; extern CVirtualMachine* g_pVirtualMachine;
extern unsigned char DAT_00B593FC; extern unsigned char DAT_00B59400; extern unsigned char DAT_00B59403;
class ScriptCommand { public: int GETITEMSININVENTORY(int,int); };
#pragma strict_gs_check(on)
// FUNCTION: 0x00672410
int ScriptCommand::GETITEMSININVENTORY(int commandId,int argumentCount) {
 std::vector<int> items(0); int filter=0; int mode=1; std::wstring tag; int extra=0; int object=-1;
 if (!g_pVirtualMachine->StackPopObject(&object)) return -0x27f;
 if (!g_pVirtualMachine->StackPopInteger(&mode)) return -0x27f;
 if (!g_pVirtualMachine->StackPopInteger(&filter)) return -0x27f;
 if (!g_pVirtualMachine->StackPopString(&tag)) return -0x27f;
 if (argumentCount>4 && !g_pVirtualMachine->StackPopInteger(&extra)) return -0x27f;
 CGameObject* obj=g_clientExoApp->GetGameObjectById(object);
 if(obj) {
  if(obj->objectType==DAT_00B593FC) {
   CCCreature* creature=(CCCreature*)obj->vf10();
   if(creature && creature->inventory.Get()) {
    if(mode>0) {
     ItemIteratorHandle it(creature->inventory.Get());
     for (;;) {
      if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false)) break;
      if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
       if ((!filter || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->type==filter) && (!tag.size() || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tag == *(ECBase::ECString*)&tag)) {
        int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id);
       }
      }
      if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
     }
    }
    if(mode!=2) {
     ItemContainer* equipment=creature->equipment.Get();
     if(extra) {
     equipment = (ItemContainer*)((char*)equipment + 8);
     ItemIteratorHandle it(((ContainerAttribute*)equipment)->Get());
     for (;;) {
      if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false)) break;
      if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
       if ((!filter || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->type==filter) && (!tag.size() || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tag == *(ECBase::ECString*)&tag)) {
        int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id);
       }
      }
      if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
     }
     } else {
     ItemIteratorHandle it(equipment);
     for (;;) {
      if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false)) break;
      if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
       if ((!filter || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->type==filter) && (!tag.size() || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tag == *(ECBase::ECString*)&tag)) {
        int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id);
       }
      }
      if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
     }
     }
    }
   }
  } else if(obj->objectType==DAT_00B59400) {
   CPlaceable* placeable=(CPlaceable*)obj->vf24();
   if(placeable && placeable->inventory.Get()) {
    ItemIteratorHandle it(placeable->inventory.Get());
    for (;;) {
      if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false)) break;
     if((it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) && (!tag.size() || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tag == *(ECBase::ECString*)&tag)) { int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id); }
     if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
    }
   }
  } else if(obj->objectType==DAT_00B59403) {
   Store* placeable=reinterpret_cast<Store* (__thiscall*)(CGameObject*)>((*reinterpret_cast<void***>(obj))[20])(obj);
   if(placeable && placeable->inventory.Get()) {
    ItemIteratorHandle it(placeable->inventory.Get());
    for (;;) {
      if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false)) break;
     if((it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) && (!tag.size() || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tag == *(ECBase::ECString*)&tag)) { int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id); }
     if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
    }
   }
  }
 }
 ScriptArray* arr=new ScriptArray((std::ScriptVector<int>*)&items);
 if(!g_pVirtualMachine->StackPushArray(arr)) return -0x27e;
 delete arr; return 0;
}








