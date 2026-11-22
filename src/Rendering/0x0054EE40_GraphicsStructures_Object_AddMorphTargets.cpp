#define __PLACEMENT_NEW_INLINE
void* operator new(unsigned, void*) throw();
#include <windows.h>
#include <xstring>
// This specialization also has an out-of-line copy assignment operator.
#pragma push_macro("insert")
#define insert(...) operator=(const basic_string&); basic_string& insert(__VA_ARGS__) __pragma(pop_macro("insert"))
#include "ECBase/ECString.h"
#define _interlockedbittestandset _vc8_interlockedbittestandset
#define _interlockedbittestandreset _vc8_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <xmmintrin.h>

#define std HolderStorage
#define ECBase HolderArrays
#define Mutex HolderMutex
#include "Multithreading/SynchSafePointerListBase.h"
#undef Mutex
#undef ECBase
#undef std
#define std PointerListStorage
#define Core PointerListCore
#define SynchSafePointerListBase PointerListBaseLayout
#include "Multithreading/SynchSafePointerList.h"
#undef SynchSafePointerListBase
#undef Core
#undef std

#define std NodeStorage
#define ECString NodeStringLayout
#define Object NodeOwnerLayout
#define __PLACEMENT_NEW_INLINE
#include "GraphicsStructures/ObjectNode.h"

#undef Object
#undef ECString
#undef std

#pragma intrinsic(_ReadWriteBarrier)

// Keep the two parameter reads after their morph accessor calls.
// The vector accessors below use the VC8 checked front/back operations.
namespace D3DDriver { class D3DGraphicsDriverManager { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* GetDriver(); static D3DGraphicsDriverManager* Get(); }; }

namespace std { template<class T> class list { public: int data[3]; ~list() throw(); void clear(); void push_back(T const&); }; }
namespace Core { template<class T> class ListQueue : public std::list<T> { public: ListQueue(T); T PopFront(); T defaultValue; }; }
namespace Multithreading {
template<> class SynchSafePointer<GraphicsStructures::Morph> : public General::SafePointer {
public:
 GraphicsStructures::Morph* target;
 int pad;
 __declspec(noinline) GraphicsStructures::Morph* Get() { return target; }
};
}
namespace GraphicsStructures {
class MorphBlueprintMethods {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6();
 virtual void ApplyMorph(General::SafePointer*,void*,bool);
};
template<class T> __forceinline T* Begin(NodeStorage::vector<T>& storage) {
 std::vector<T>& v = reinterpret_cast<std::vector<T>&>(storage);
 if (!v.empty()) return &v.front(); return 0;
}
template<class T> __forceinline T* End(NodeStorage::vector<T>& storage) {
 std::vector<T>& v = reinterpret_cast<std::vector<T>&>(storage);
 if (!v.empty()) return &v.back()+1; return 0;
}
}
namespace ECBase {
template<> class ECDynArray<ECString> : public std::vector<ECString> {
public:
 ECDynArray& operator=(const ECDynArray&);
};
}
namespace GraphicsStructures {
typedef ECBase::ECDynArray<ECBase::ECString> MorphParameterArray;
class Morph : public virtual Multithreading::SynchSafePointerList<Morph> {
public:
 virtual ~Morph();
 virtual void GetMemoryFootprint(int*, int*);
 std::wstring name;
 int pad24[(0x90-0x24)/4];
 MorphParameterArray unk90, unkA0;
 int padB0[(0x154-0xb0)/4];
 Morph(void*);
 void AddTargets(const void*);
 void ApplyMaterialParameters(const void*);
};
class Object { public:
virtual void vf0();
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual void vf25();
virtual void vf26();
virtual void vf27();
virtual void vf28();
virtual void vf29();
virtual void vf30();
virtual void vf31();
virtual void vf32();
virtual void vf33();
virtual void vf34();
virtual void vf35();
virtual void vf36();
virtual void vf37();
virtual void vf38();
virtual void vf39();
virtual void vf40();
virtual void vf41();
virtual void vf42();
virtual void vf43();
virtual void vf44();
virtual void vf45();
virtual void vf46();
virtual void vf47();
virtual void vf48();
virtual void vf49();
virtual void vf50();
virtual void vf51();
virtual void vf52();
virtual void vf53();
virtual void vf54();
virtual void vf55();
virtual void vf56();
virtual void vf57();
virtual void vf58();
virtual ECBase::ECString* GetHeadBaseNodeName();
char pad[0x50-4]; ObjectNode* rootNode; char pad1[0xe4-0x54]; bool placeChanged, transformsPending; char pad2[0x274-0xe6]; Multithreading::SynchSafePointer<Morph> morphRef;
bool AddMorphTargets(const std::wstring*, void*);
}; }
using namespace GraphicsStructures;
// FUNCTION: 0x0054EE40
bool Object::AddMorphTargets(const std::wstring* name, void* preset) {
 Object* self = this;
 void* driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetDriver();
 int existing = 1;
 if (!self->morphRef.target) { self->morphRef.Assign(new Morph(driver)); self->morphRef.Get()->AddTargets(preset); existing=0; }
 Morph* morph = self->morphRef.Get();
 _ReadWriteBarrier();
 morph->name = *name;
 morph = self->morphRef.Get();
 _ReadWriteBarrier();
 morph->unk90 = *static_cast<const MorphParameterArray*>(preset);
 morph = self->morphRef.Get();
 morph->unkA0 = static_cast<const MorphParameterArray*>(preset)[1];
 self->morphRef.Get()->ApplyMaterialParameters(preset);
 self->transformsPending=true; self->placeChanged=true;
 Core::ListQueue<ObjectNode*> queue(0);
 ObjectNode* node=self->rootNode; ObjectNode* head=0;
 while(node) {
  reinterpret_cast<MorphBlueprintMethods*>(node->blueprint)->ApplyMorph(&self->morphRef,(char*)preset+0x20,false);
  node->ApplyMorph(self->morphRef.Get(),0,existing);
  if (*reinterpret_cast<ECBase::ECString*>(node->GetName()) == *((Object*)((char*)this-8))->GetHeadBaseNodeName()) head=node;
  else { for (ObjectNode** i=Begin(node->children); i!=End(node->children); ++i) queue.push_back(*i); }
  node=queue.PopFront();
 }
 if(head) { queue.clear(); for(ObjectNode** i=Begin(head->children);i!=End(head->children);++i) queue.push_back(*i);
  while((node=queue.PopFront())!=0) { reinterpret_cast<MorphBlueprintMethods*>(node->blueprint)->ApplyMorph(&self->morphRef,(char*)preset+0x20,true); node->ApplyMorph(self->morphRef.Get(),0,existing); for(ObjectNode** i=Begin(node->children);i!=End(node->children);++i) queue.push_back(*i); }
  self->rootNode->UpdateBindPose(const_cast<Math::Matrix4x4f*>(&Math::Matrix4x4f::GetIdentity()));
 }
 return true;
}
