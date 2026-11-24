#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/MaterialObjectInstance.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// No headers yet: the two classes as this unit uses them (kept from master).
namespace Animation { class ModelAnimationTree { public:
virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5();
virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
virtual void vf24(); virtual void vf25(); virtual void vf26();
virtual void vf6C(); GraphicsStructures::Object* owner; }; }
namespace Graphics {
class IRenderableNode { public:
virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual ECBase::ECString* GetName(); virtual void vf14(); virtual MaterialObjectInstance* GetMaterialInstance();
char pad[0x20]; unsigned flags; int unk28; void SyncUmbraProperties(unsigned);
 __forceinline void CopyFlagsFrom(const IRenderableNode* other) { unsigned old=flags; unsigned value=other->flags; flags=value; if (value != old) SyncUmbraProperties(old); }
};
}

// Out of line in the exe (one COMDAT per element size, folded): kept so by these declarations.
namespace std {
template<> vector<GraphicsStructures::Object*>::vector(const vector&);
template<> void vector<Animation::ModelAnimationTree*>::resize(size_type);
template<> void vector<unsigned __int64>::resize(size_type);
template<> void vector<void*>::resize(size_type);
template<> void vector<GraphicsStructures::Object*>::_Tidy() throw();
template<> void vector<unsigned int>::_Tidy() throw();
}

// FUNCTION: 0x0054E180
void GraphicsStructures::Object::TakeOverFrom(Object* source, bool takePhysics, bool copyMaterials)
{
 if (!source || source == this) return;
 ECBase::ECDynArray<Object*> attached(source->attachedObjects);
 if (takePhysics) { Physics::PhysicsObject* p = (Physics::PhysicsObject*)source->DetachPhysicsObject(); UpdateTransforms(0); SetPhysicsObject(p); }
 Graphics::ISceneInstance* scene = source->GetScene();
 if (scene) { scene->RemoveObject(static_cast<Graphics::IBaseObject*>(source), false); scene->AddObject(this, !takePhysics); }
 Math::Vector4f place = static_cast<Graphics::IRenderable*>(source)->GetPlace();
 Quaternion orientation = static_cast<Graphics::IRenderable*>(source)->GetOrientation();
 SetPlace(&place); SetOrientation(&orientation);
 animationScale.v = source->animationScale.v; _ReadWriteBarrier();
 SetRoom(source->room); ClearFlagBits(~0u); SetFlagBits(source->flags); SetFlagBits(0x80000);
 animationTrees.DeleteAll(false); animationTrees.resize(source->animationTrees.size());
 for (unsigned i = 0; i < source->animationTrees.GetSize(); ++i) { Animation::ModelAnimationTree* tree = source->animationTrees[i]; tree->vf6C(); tree->owner = this; animationTrees[i] = tree; }
 source->animationTrees.resize(0); source->unk19C.resize(0); source->unk18C.resize(0);
 source->ReleaseDependents(); dependents = source->dependents; source->dependents.Clear(false); RebindDependents();
 dependencies = source->dependencies;
 for (unsigned i = 0; i < dependencies.size(); ++i) { Dependency* d = dependencies[i]; if (d->IsAttachment()) { d->OnDetached(); static_cast<ObjectAttachDependency*>(d)->follower = this; d->OnAttached(); } }
 source->dependencies.Clear(false);
 for (unsigned i = 0; i < attached.size(); ++i) { BindEmittersToPhysics(attached[i]); }
 ECBase::ECDynArray<unsigned int> srcNodes; ECBase::ECDynArray<unsigned int> dstNodes;
 source->GetNodesOfKind(1, &srcNodes); GetNodesOfKind(1, &dstNodes);
 unsigned ns = srcNodes.size(); unsigned nd = dstNodes.size();
 if (ns > 0) { Graphics::IRenderableNode* first = (Graphics::IRenderableNode*)srcNodes[0];
 if (first && (first->flags & 0x4000)) { int value = first->unk28; for (unsigned i = 0; i < nd; ++i) ((Graphics::IRenderableNode*)dstNodes[i])->unk28 = value; }
 }
 if (copyMaterials) for (unsigned i = 0; i < ns; ++i) { Graphics::IRenderableNode* a = (Graphics::IRenderableNode*)srcNodes[i]; Graphics::MaterialObjectInstance* mat = a->GetMaterialInstance(); ECBase::ECString* name = a->GetName(); for (unsigned j = 0; j < nd; ++j) { Graphics::IRenderableNode* b = (Graphics::IRenderableNode*)dstNodes[j]; Graphics::MaterialObjectInstance* bm = b->GetMaterialInstance(); if (*name == *b->GetName()) { bm->CopyParametersFrom(mat); b->CopyFlagsFrom((Graphics::IRenderableNode*)srcNodes[i]); break; } } }
 ApplyRemoteMaterial(source->appliedRemoteMaterial); animationSpeed = source->animationSpeed; SyncUmbraProxyVisibility();
}
