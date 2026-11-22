#include <new>
#include <vector>
#include "Math/Matrix4x4f.h"
#include <stdlib.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

// Keep the two parameter reads after their morph accessor calls.
// The vector accessors below use the VC8 checked front/back operations.
namespace std { template<> wstring& wstring::operator=(const wstring&); }
namespace ECBase { class ECString { public: bool operator==(const ECString&); ECString& operator=(const ECString&); char data[28]; }; }
namespace GraphicsStructures { class Morph; class ObjectNode; }
namespace General { class SafePointer { public: void* target; int pad; SafePointer& Assign(void*); }; }
namespace Multithreading { template<class T> class SynchSafePointer : public General::SafePointer { public: __declspec(noinline) T* Get() { return static_cast<T*>(target); } }; }
namespace Multithreading {
class SynchSafePointerListBase {
public:
 SynchSafePointerListBase();
 virtual ~SynchSafePointerListBase();
 virtual bool IsUnreferenced();
 int unk4[3];
 unsigned strongCount;
 int mutexPad[4];
 int unk28[5];
};
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
 SynchSafePointerList();
 ~SynchSafePointerList();
};
}
namespace D3DDriver { class D3DGraphicsDriverManager { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* GetDriver(); static D3DGraphicsDriverManager* Get(); }; }

namespace std { template<class T> class list { public: int data[3]; ~list() throw(); void clear(); void push_back(T const&); }; }
namespace Core { template<class T> class ListQueue : public std::list<T> { public: ListQueue(T); T PopFront(); T defaultValue; }; }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 void* operator=(void*);
 __forceinline T* Begin() { if (!empty()) return &front(); return 0; }
 __forceinline T* End() { if (!empty()) return &back()+1; return 0; }
};
}
namespace GraphicsStructures {
class Morph : public virtual Multithreading::SynchSafePointerList<Morph> {
public:
 virtual ~Morph();
 virtual void GetMemoryFootprint(int*, int*);
 std::wstring name;
 int pad24[(0x90-0x24)/4];
 ECBase::ECDynArray<ECBase::ECString> unk90, unkA0;
 int padB0[(0x144-0xb0)/4];
 Morph(void*);
 void AddTargets(const void*);
 void ApplyMaterialParameters(const void*);
};
class ObjectNode;
class ObjectNodeBlueprint { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void ApplyMorph(General::SafePointer*,void*,bool); };
class ObjectNode { public:
virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual ECBase::ECString* GetName(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void UpdateBindPose(void*); virtual void ApplyMorph(Morph*,int,int);
char pad[12]; ECBase::ECDynArray<ObjectNode*> children; char pad1[0x174-0x20]; ObjectNodeBlueprint* blueprint;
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
 morph->unk90 = preset;
 morph = self->morphRef.Get();
 morph->unkA0 = (char*)preset+0x10;
 self->morphRef.Get()->ApplyMaterialParameters(preset);
 self->transformsPending=true; self->placeChanged=true;
 Core::ListQueue<ObjectNode*> queue(0);
 ObjectNode* node=self->rootNode; ObjectNode* head=0;
 while(node) {
  node->blueprint->ApplyMorph(&self->morphRef,(char*)preset+0x20,false);
  node->ApplyMorph(self->morphRef.Get(),0,existing);
  if (*node->GetName() == *((Object*)((char*)this-8))->GetHeadBaseNodeName()) head=node;
  else { for (ObjectNode** i=node->children.Begin(); i!=node->children.End(); ++i) queue.push_back(*i); }
  node=queue.PopFront();
 }
 if(head) { queue.clear(); for(ObjectNode** i=head->children.Begin();i!=head->children.End();++i) queue.push_back(*i);
  while((node=queue.PopFront())!=0) { node->blueprint->ApplyMorph(&self->morphRef,(char*)preset+0x20,true); node->ApplyMorph(self->morphRef.Get(),0,existing); for(ObjectNode** i=node->children.Begin();i!=node->children.End();++i) queue.push_back(*i); }
  self->rootNode->UpdateBindPose(Math::Matrix4x4f::GetIdentity());
 }
 return true;
}
