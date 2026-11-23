#define NOMINMAX
#include <xmmintrin.h>
#include "ECBase/ECString.h"
#include <vector>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct __declspec(align(16)) Vec { float x,y,z,w; };
namespace Graphics { class IBaseObject; }

// The scene header carries partial container and interface declarations.
#define ECDynArray SceneDynArray
#define vf10() vf10(Vec*)
#define vfD4() vfD4(Graphics::IBaseObject*)
#define vf68() vf68(int, void*)
namespace SceneContainers { using std::pair; }
#define std SceneContainers
#define Object SceneObject
#define IRenderable SceneRenderable
#include "Graphics/ISceneInstance.h"
#undef vf10
#undef vfD4
#undef vf68
#undef ECDynArray
#undef IRenderable
#undef Object
#undef std
#define std DependencyTypes
#define Object DependencyObject
#define OnAttached(parameter) OnAttached()
#define OnDetached(parameter) OnDetached()
#include "GraphicsStructures/Dependency.h"
#undef OnDetached
#undef OnAttached
#undef Object
#undef std
// The getters write their results through caller-provided storage.
#define GetPlace() GetPlace(Vec*)
#define GetOrientation() GetOrientation(Vec*)
#include "Graphics/IRenderable.h"
#undef GetPlace
#undef GetOrientation

namespace Physics { class PhysicsObject; }
namespace GraphicsStructures { class Object; class Dependency; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Animation { class ModelAnimationTree { public:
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
virtual void vf6C(); GraphicsStructures::Object* owner; }; }
namespace Graphics {

class MaterialObjectInstance { public: void CopyParametersFrom(MaterialObjectInstance*); };
class IRenderableNode { public:
virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual ECBase::ECString* GetName(); virtual void vf14(); virtual MaterialObjectInstance* GetMaterialInstance();
char pad[0x20]; unsigned flags; int unk28; void SyncUmbraProperties(unsigned);
 __forceinline void CopyFlagsFrom(const IRenderableNode* other) { unsigned old=flags; unsigned value=other->flags; flags=value; if (value != old) SyncUmbraProperties(old); }
};
}
namespace std {
template<> vector<GraphicsStructures::Object*>::vector(const vector&);
template<> vector<Graphics::IRenderableNode*>::vector(size_type);
template<> void vector<GraphicsStructures::Object*>::_Tidy() throw();
template<> void vector<Graphics::IRenderableNode*>::_Tidy() throw();
template<> vector<Animation::ModelAnimationTree*>::size_type vector<Animation::ModelAnimationTree*>::size() const;
template<> void vector<Animation::ModelAnimationTree*>::resize(size_type);
template<> void vector<unsigned __int64>::resize(size_type);
template<> void vector<void*>::resize(size_type);
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 static T s_default;
 ECDynArray(const ECDynArray& o) : std::vector<T>(o) {}
 ECDynArray() : std::vector<T>(0u) {}
 void DeleteAll(bool); void Clear(bool); void operator=(const ECDynArray&);
 unsigned count() const { return this->_Myfirst == 0 ? 0 : unsigned(this->_Mylast - this->_Myfirst); }
 T& operator[](unsigned i) { if (!(i<count())) _invalid_parameter_noinfo(); return this->_Myfirst[i]; }
 T& At(unsigned i) { if (i < count()) return (*this)[i]; return s_default; }
};
}
class PtrVector_AtOrDefault { public: static Graphics::IRenderableNode* s_default;
 static __forceinline Graphics::IRenderableNode*& At(ECBase::ECDynArray<Graphics::IRenderableNode*>& v,unsigned i) { if (i<v.count()) return v[i]; return s_default; }
};
namespace GraphicsStructures {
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
virtual Graphics::ISceneInstance* GetScene();
char pad0[0x90-16]; ECBase::ECDynArray<Object*> emitters;
char pad1[0x17c-0xa0]; ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
ECBase::ECDynArray<unsigned __int64> unk18c; ECBase::ECDynArray<void*> unk19c;
char pad2[0x1f8-0x1ac]; ECBase::ECDynArray<Dependency*> dependencies;
char pad3[0x258-0x208]; void* room; int unk25c; unsigned flags; ECBase::ECDynArray<Dependency*> dependents;
char pad4[0x290-0x274]; __m128 animationScale;
char pad5[0x2e8-0x2a0]; double animationSpeed; char pad6[8]; void* appliedRemoteMaterial;
Physics::PhysicsObject* DetachPhysicsObject(); void SetPhysicsObject(Physics::PhysicsObject*); void ApplyRemoteMaterial(void*); void SyncUmbraProxyVisibility(); void TakeOverFrom(Object*,bool,bool);
};
}
// These slots have incomplete parameter or return declarations in the headers.
template<class F, class T> __forceinline F slot(T* object, unsigned offset) {
 return reinterpret_cast<F>((*reinterpret_cast<void***>(object))[offset / 4]);
}
// At this call site the dependency predicate returns its result in AL.
struct DependencyPredicate : Graphics::IMemoryFootprint {
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual bool vf14();
};
typedef bool (__thiscall *Bound)(GraphicsStructures::Dependency*);
typedef void (__thiscall *Notification)(GraphicsStructures::Dependency*);
typedef void (__thiscall *ReadTransform)(Graphics::IRenderable*, Vec*);
typedef void (__thiscall *SetPlace)(Graphics::IBaseObject*, Vec*);
typedef void (__thiscall *BindEmitter)(Graphics::IBaseObject*, Graphics::IBaseObject*);
typedef void (__thiscall *GetNodes)(Graphics::IBaseObject*, int, ECBase::ECDynArray<Graphics::IRenderableNode*>*);
namespace Core { template<class T> void VectorClear(ECBase::ECDynArray<T>* a, bool); }

// FUNCTION: 0x0054E180
void GraphicsStructures::Object::TakeOverFrom(Object* source, bool takePhysics, bool copyMaterials)
{
 if (!source || source == this) return;
 ECBase::ECDynArray<Object*> emittersCopy(source->emitters);
 if (takePhysics) { Physics::PhysicsObject* p=source->DetachPhysicsObject(); ((Graphics::SceneRenderable*)((char*)this+4))->UpdateTransforms(0); SetPhysicsObject(p); }
 Graphics::ISceneInstance* scene=source->GetScene();
 if (scene) { scene->RemoveObject((Graphics::IBaseObject*)((char*)source+8),false); scene->AddObject(this ? (Graphics::IBaseObject*)((char*)this+8) : 0,!takePhysics); }
 Vec place, orientation;
 ((Graphics::IRenderable*)((char*)source+4))->GetPlace(&place); ((Graphics::IRenderable*)((char*)source+4))->GetOrientation(&orientation);
 ((Graphics::IBaseObject*)((char*)this+8))->vf10(&place); ((Graphics::IBaseObject*)((char*)this+8))->SetOrientation(reinterpret_cast<const Quaternion&>(orientation));
 animationScale=source->animationScale; _ReadWriteBarrier();
 ((Graphics::IBaseObject*)((char*)this+8))->SetRoom(source->room); ((Graphics::IBaseObject*)((char*)this+8))->ClearFlagBits(~0u); ((Graphics::IBaseObject*)((char*)this+8))->SetFlagBits(source->flags); ((Graphics::IBaseObject*)((char*)this+8))->SetFlagBits(0x80000);
 animationTrees.DeleteAll(false); animationTrees.resize(source->animationTrees.count());
 for (unsigned i=0;i<source->animationTrees.size();++i) { Animation::ModelAnimationTree* tree=source->animationTrees.At(i); tree->vf6C(); tree->owner=this; animationTrees.At(i)=tree; }
 source->animationTrees.resize(0); source->unk19c.resize(0); source->unk18c.resize(0);
 ((Graphics::IBaseObject*)((char*)source+8))->vfE4(); dependents=source->dependents; source->dependents.Clear(false); ((Graphics::IBaseObject*)((char*)this+8))->vfE8();
 dependencies=source->dependencies;
 for(unsigned i=0; i<dependencies.count(); ++i) { Dependency* d=dependencies.At(i); if(reinterpret_cast<DependencyPredicate*>(d)->vf14()) { d->OnDetached(); d->owner=reinterpret_cast<DependencyObject*>(this); d->OnAttached(); } }
 source->dependencies.Clear(false);
 for(unsigned i=0;i<emittersCopy.count();++i) { Object* o=emittersCopy.At(i); ((Graphics::IBaseObject*)((char*)this+8))->vfD4(o ? (Graphics::IBaseObject*)((char*)o+8) : 0); }
 ECBase::ECDynArray<Graphics::IRenderableNode*> srcNodes; ECBase::ECDynArray<Graphics::IRenderableNode*> dstNodes;
 ((Graphics::IBaseObject*)((char*)source+8))->vf68(1,&srcNodes); ((Graphics::IBaseObject*)((char*)this+8))->vf68(1,&dstNodes);
 unsigned ns=srcNodes.count(); unsigned nd=dstNodes.count();
 if(ns > 0) { Graphics::IRenderableNode* first=PtrVector_AtOrDefault::At(srcNodes,0);
 if(first && (first->flags & 0x4000)) { int value=first->unk28; for(unsigned i=0;i<nd;++i) (PtrVector_AtOrDefault::At(dstNodes,i))->unk28=value; }
 }
 if(copyMaterials) for(unsigned i=0;i<ns;++i) { Graphics::IRenderableNode* a=PtrVector_AtOrDefault::At(srcNodes,i); Graphics::MaterialObjectInstance* mat=a->GetMaterialInstance(); ECBase::ECString* name=a->GetName(); for(unsigned j=0;j<nd;++j) { Graphics::IRenderableNode* b=PtrVector_AtOrDefault::At(dstNodes,j); Graphics::MaterialObjectInstance* bm=b->GetMaterialInstance(); if(*name==*b->GetName()) { bm->CopyParametersFrom(mat); b->CopyFlagsFrom(PtrVector_AtOrDefault::At(srcNodes,i)); break; } } }
 ApplyRemoteMaterial(source->appliedRemoteMaterial); animationSpeed=source->animationSpeed; SyncUmbraProxyVisibility();
}


