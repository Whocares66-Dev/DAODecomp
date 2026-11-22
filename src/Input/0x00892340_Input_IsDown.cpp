#include <windows.h>
extern "C" void _ReadWriteBarrier();
#include "InputModes.h"  // verified class header (tools/adopt.py)
#define Input InputHeader
#include "Input/StateAnswer.h"  // verified class header (tools/adopt.py)
#include "Input/DeviceStates.h"  // verified class header (tools/adopt.py)
#undef Input
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct _Tree_iterator { struct Node { int unk0; Node* end; }; Node* owner; Node* node; };
template<> class pair<_Tree_iterator<int>, bool> { public: pair(); _Tree_iterator<int> first; bool second; };
}
namespace ECBase { template<class T> class ECList { public: void ListFrontOrDefault(void*); void* GetNext_0xC(void*); int unk0[3]; int unkC; }; }
namespace stdext { template<class K,class V> struct hash_map { void* operator[](const int*); }; }
class InputBinding { public: int* FirstKey(int*); int* SecondKey(int*); char pad[9]; char unk9; };
class Input { public:
 class Binding { public: int unk0[3]; };
 class BindingList: public ECBase::ECList<int> {};
#pragma pack(push,4)
 typedef InputHeader::StateAnswer StateAnswer;
#pragma pack(pop)
 typedef InputHeader::DeviceStates DeviceStates;
 bool IsDown(int*);
 std::vector<Binding> bindings; stdext::hash_map<int,BindingList> map;
};
// FUNCTION: 0x00892340
bool Input::IsDown(int* key) {
 if (!((InputModes*)InputModes::Get())->AllowsInput(*(const std::wstring*)key)) return false;
 BindingList* list=(BindingList*)map[key];
 struct Iterator {
   std::pair<std::_Tree_iterator<int>,bool> position;
   __forceinline unsigned& Get(bool valid, BindingList* list) {
     _ReadWriteBarrier();
     if(valid) {
       typedef std::_Tree_iterator<int>::Node Node;
       Node* owner=static_cast<Node* volatile&>(position.first.owner);
       if (!owner) _invalid_parameter_noinfo();
       Node* node=static_cast<Node* volatile&>(position.first.node);
       if (node == owner->end) _invalid_parameter_noinfo();
       return *(unsigned*)((char*)node+8);
     }
     return (unsigned&)list->unkC;
   }
 } iter;
 std::pair<std::_Tree_iterator<int>,bool>& it=iter.position;
 bool result=false;
 list->ListFrontOrDefault(&it);
 while (bool valid=it.second) {
   unsigned* index=&iter.Get(valid,list);
   InputBinding* b=(InputBinding*)&bindings[*index];
   if (b->unk9) {
     StateAnswer a, c; int k1,k2;
     ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->FirstKey(&k1), &a);
     ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->SecondKey(&k2), &c);
     result = result || (a.AsBool() && c.AsBool());
   } else {
     StateAnswer a; int k1,k2;
     if (*b->FirstKey(&k1)) {
       ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->FirstKey(&k2), &a);
       result = result || a.AsBool();
     }
   }
   list->GetNext_0xC(&it);
 }
 return result;
}
