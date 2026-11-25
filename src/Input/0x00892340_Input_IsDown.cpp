#include <windows.h>
extern "C" void _ReadWriteBarrier();
#include "InputModes.h"  // verified class header (tools/adopt.py)
#include "Input.h"
#include "Input/StateAnswer.h"
#include "Input/DeviceStates.h"
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct _Tree_iterator { struct Node { int unk0; Node* end; }; Node* owner; Node* node; };
template<> class pair<_Tree_iterator<int>, bool> { public: pair(); _Tree_iterator<int> first; bool second; };
}
// FUNCTION: 0x00892340
bool Input::IsDown(int* key) {
 if (!((InputModes*)InputModes::Get())->AllowsInput((unsigned int*)key)) return false;
 BindingList* list=&map[*key];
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
 list->GetFirst((BindingList::Cursor*)&it);
 while (bool valid=it.second) {
   unsigned* index=&iter.Get(valid,list);
   InputBinding* b=(InputBinding*)&bindings[*index];
   if (b->unk9) {
     Input::StateAnswer a, c; int k1,k2;
     ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->FirstKey(&k1), &a);
     ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->SecondKey(&k2), &c);
     result = result || (a.AsBool() && c.AsBool());
   } else {
     Input::StateAnswer a; int k1,k2;
     if (*b->FirstKey(&k1)) {
       ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->FirstKey(&k2), &a);
       result = result || a.AsBool();
     }
   }
   list->GetNext_0xC((BindingList::Cursor*)&it);
 }
 return result;
}
