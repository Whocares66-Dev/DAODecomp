#include "ItemIteratorHandle.h"
#include "ScriptArray.h"
namespace std {
template<> class vector<int> { public: vector(unsigned int); ~vector() { _Tidy(); } void _Tidy() throw(); void push_back(const int&); int pad[4]; };
class wstring { public: char data[20]; unsigned int size; int cap; wstring(); ~wstring(); };
}
namespace ECBase { class ECString { public: bool operator==(const ECString&); }; }
class Item { public: char pad[0xb8]; ECBase::ECString tag; char pad2[0x464-0xb9]; unsigned short type; };
class ItemIteratorImpl : public ItemIterator { public: virtual void Next(); virtual void unk08(); virtual bool IsValid(); virtual Item* Current(); virtual int CurrentId(); };
namespace SmartData { class Attribute { public: ItemContainer* Get(); char pad[16]; }; }
class CCCreature { public: char pad[0xbe0]; SmartData::Attribute inventory; SmartData::Attribute equipment; };
class CPlaceable { public: char pad[0x678]; SmartData::Attribute inventory; };
class CGameObject { public: virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual CCCreature* GetCreature(); virtual void f(); virtual void g(); virtual void h(); virtual void i(); virtual CPlaceable* GetPlaceable(); char pad[0x10]; unsigned char type; };
class CClientExoApp { public: CGameObject* GetGameObjectById(int); }; extern CClientExoApp* g_clientExoApp;

class CVirtualMachine { public: int StackPopObject(int*); int StackPopInteger(int*); int StackPopString(std::wstring*); int StackPushArray(ScriptArray*); }; extern CVirtualMachine* g_VirtualMachine;
extern unsigned char DAT_00B593FC; extern unsigned char DAT_00B59400;
class ClientScriptCommand { public: int GETITEMSININVENTORY(int,int); };
// FUNCTION: 0x006DA490
int ClientScriptCommand::GETITEMSININVENTORY(int commandId,int argumentCount) {
 std::vector<int> items(0); int filter=0; int mode=1; std::wstring tag; int object=-1;
 if (!g_VirtualMachine->StackPopObject(&object)) return -0x27f;
 if (!g_VirtualMachine->StackPopInteger(&mode)) return -0x27f;
 if (!g_VirtualMachine->StackPopInteger(&filter)) return -0x27f;
 if (!g_VirtualMachine->StackPopString(&tag)) return -0x27f;
 CGameObject* obj=g_clientExoApp->GetGameObjectById(object);
 if(obj) {
  if(obj->type==DAT_00B593FC) {
   CCCreature* creature=obj->GetCreature();
   if(creature && creature->inventory.Get()) {
    if(mode>0) {
     ItemIteratorHandle it(creature->inventory.Get());
     for (;;) {
      if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValid() : false)) break;
      if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
       if ((!filter || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->type==filter) && (!tag.size || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tag == *(ECBase::ECString*)&tag)) {
        int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id);
       }
      }
      if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
     }
    }
    if(mode!=2) {
     ItemIteratorHandle it(creature->equipment.Get());
     for (;;) {
      if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValid() : false)) break;
      if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
       if ((!filter || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->type==filter) && (!tag.size || (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0)->tag == *(ECBase::ECString*)&tag)) {
        int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id);
       }
      }
      if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
     }
    }
   }
  } else if(obj->type==DAT_00B59400) {
   CPlaceable* placeable=obj->GetPlaceable();
   if(placeable && placeable->inventory.Get()) {
    ItemIteratorHandle it(placeable->inventory.Get());
    for (;;) {
      if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValid() : false)) break;
     if(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) { int id=it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; items.push_back(id); }
     if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
    }
   }
  }
 }
 ScriptArray* arr=new ScriptArray(&items);
 if(!g_VirtualMachine->StackPushArray(arr)) return -0x27e;
 delete arr; return 0;
}





