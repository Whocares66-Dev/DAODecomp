#include <xmmintrin.h>
#include <intrin.h>
struct __declspec(align(16)) Vec { float x,y,z,w; };
namespace Physics { class PhysicsObject; }
namespace GraphicsStructures { class Object; class Dependency; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector { public:
 int unk; T* first; T* last; T* end;
 vector(unsigned n); vector(const vector&); void _Tidy() throw();
 ~vector() { _Tidy(); }
 void resize(unsigned); unsigned size();
 unsigned count() const { return first == 0 ? 0 : unsigned(last-first); }
 T& operator[](unsigned i) { if (!(i<count())) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase {
class ECString { public: bool operator==(const ECString&); };
template<class T> class ECDynArray : public std::vector<T> { public:
 static T s_default;
 ECDynArray(const ECDynArray& o) : std::vector<T>(o) {}
 ECDynArray() : std::vector<T>(0) {}
 void DeleteAll(bool); void Clear(bool); void operator=(const ECDynArray&);
 unsigned count() const { return std::vector<T>::count(); }
 T& at(unsigned i) { if (i < count()) return std::vector<T>::operator[](i); return s_default; }
};
}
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
class ISceneInstance { public: void RemoveObject(void*,bool); void AddObject(void*,bool); };
}
class PtrVector_AtOrDefault { public: static Graphics::IRenderableNode* s_default;
 static __forceinline Graphics::IRenderableNode*& At(ECBase::ECDynArray<Graphics::IRenderableNode*>& v,unsigned i) { if (i<v.count()) return v[i]; return s_default; }
};
namespace GraphicsStructures {
class Dependency { public: virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual void vf10(); virtual bool vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); char pad[0x28]; Object* owner; };
class Object;
}
namespace Graphics {
class IRenderable { public: virtual void UpdateTransforms(void*); virtual void vf4(); virtual void vf8(); virtual void GetPlace(void*); virtual void GetOrientation(void*); };
class IBaseObject { public:
virtual void vf0();
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void SetPlace(void*);
virtual void vf5();
virtual void vf6();
virtual void SetOrientation(void*);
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
virtual void GetNodesOfKind(int, ECBase::ECDynArray<Graphics::IRenderableNode*>*);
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
virtual void SetRoom(void*);
virtual void vf38();
virtual void SetFlagBits(unsigned);
virtual void ClearFlagBits(unsigned);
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
virtual void BindEmittersToPhysics(void*);
virtual void vf54();
virtual void vf55();
virtual void vf56();
virtual void ReleaseDependents();
virtual void RebindDependents(); };
}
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
namespace Core { template<class T> void VectorClear(ECBase::ECDynArray<T>* a, bool); }
// FUNCTION: 0x0054E180
void GraphicsStructures::Object::TakeOverFrom(Object* source, bool takePhysics, bool copyMaterials)
{
 if (!source || source == this) return;
 ECBase::ECDynArray<Object*> emittersCopy(source->emitters);
 if (takePhysics) { Physics::PhysicsObject* p=source->DetachPhysicsObject(); ((Graphics::IRenderable*)((char*)this+4))->UpdateTransforms(0); SetPhysicsObject(p); }
 Graphics::ISceneInstance* scene=source->GetScene();
 if (scene) { scene->RemoveObject((Graphics::IBaseObject*)((char*)source+8),false); scene->AddObject(this ? (Graphics::IBaseObject*)((char*)this+8) : 0,!takePhysics); }
 Vec place, orientation;
 ((Graphics::IRenderable*)((char*)source+4))->GetPlace(&place); ((Graphics::IRenderable*)((char*)source+4))->GetOrientation(&orientation);
 ((Graphics::IBaseObject*)((char*)this+8))->SetPlace(&place); ((Graphics::IBaseObject*)((char*)this+8))->SetOrientation(&orientation);
 animationScale=source->animationScale; _ReadWriteBarrier();
 ((Graphics::IBaseObject*)((char*)this+8))->SetRoom(source->room); ((Graphics::IBaseObject*)((char*)this+8))->ClearFlagBits(~0u); ((Graphics::IBaseObject*)((char*)this+8))->SetFlagBits(source->flags); ((Graphics::IBaseObject*)((char*)this+8))->SetFlagBits(0x80000);
 animationTrees.DeleteAll(false); animationTrees.resize(source->animationTrees.count());
 for (unsigned i=0;i<source->animationTrees.size();++i) { Animation::ModelAnimationTree* tree=source->animationTrees.at(i); tree->vf6C(); tree->owner=this; animationTrees.at(i)=tree; }
 source->animationTrees.resize(0); source->unk19c.resize(0); source->unk18c.resize(0);
 ((Graphics::IBaseObject*)((char*)source+8))->ReleaseDependents(); dependents=source->dependents; source->dependents.Clear(false); ((Graphics::IBaseObject*)((char*)this+8))->RebindDependents();
 dependencies=source->dependencies;
 for(unsigned i=0; i<dependencies.count(); ++i) { Dependency* d=dependencies.at(i); if(d->vf14()) { d->vf20(); d->owner=this; d->vf1C(); } }
 source->dependencies.Clear(false);
 for(unsigned i=0;i<emittersCopy.count();++i) { Object* o=emittersCopy.at(i); ((Graphics::IBaseObject*)((char*)this+8))->BindEmittersToPhysics(o ? (Graphics::IBaseObject*)((char*)o+8) : 0); }
 ECBase::ECDynArray<Graphics::IRenderableNode*> srcNodes; ECBase::ECDynArray<Graphics::IRenderableNode*> dstNodes;
 ((Graphics::IBaseObject*)((char*)source+8))->GetNodesOfKind(1,&srcNodes); ((Graphics::IBaseObject*)((char*)this+8))->GetNodesOfKind(1,&dstNodes);
 unsigned ns=srcNodes.count(); unsigned nd=dstNodes.count();
 if(ns > 0) { Graphics::IRenderableNode* first=PtrVector_AtOrDefault::At(srcNodes,0);
 if(first && (first->flags & 0x4000)) { int value=first->unk28; for(unsigned i=0;i<nd;++i) (PtrVector_AtOrDefault::At(dstNodes,i))->unk28=value; }
 }
 if(copyMaterials) for(unsigned i=0;i<ns;++i) { Graphics::IRenderableNode* a=PtrVector_AtOrDefault::At(srcNodes,i); Graphics::MaterialObjectInstance* mat=a->GetMaterialInstance(); ECBase::ECString* name=a->GetName(); for(unsigned j=0;j<nd;++j) { Graphics::IRenderableNode* b=PtrVector_AtOrDefault::At(dstNodes,j); Graphics::MaterialObjectInstance* bm=b->GetMaterialInstance(); if(*name==*b->GetName()) { bm->CopyParametersFrom(mat); b->CopyFlagsFrom(PtrVector_AtOrDefault::At(srcNodes,i)); break; } } }
 ApplyRemoteMaterial(source->appliedRemoteMaterial); animationSpeed=source->animationSpeed; SyncUmbraProxyVisibility();
}


