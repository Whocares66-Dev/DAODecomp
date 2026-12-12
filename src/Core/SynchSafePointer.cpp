#include "PCH/CorePCH.h"
#include "Multithreading/SynchSafePointer.h"
#include "Animation/AnimationTree.h"
#include "Animation/ModelAnimation.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialState.h"
#include "Graphics/Texture.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"
#include "Multithreading/SynchSafePointerAssign.h"

namespace Multithreading
{
template <> SynchSafePointer<int>::SynchSafePointer(int *object);
template <> void SynchSafePointer<int>::CopyFrom(const SynchSafePointer &other);
template <> SynchSafePointer<int>::~SynchSafePointer();
template <> void SynchSafePointer<int>::MakeWeak();
template <> SynchSafePointer<int> &SynchSafePointer<int>::operator=(int *object);
template <> SynchSafePointer<int> &SynchSafePointer<int>::operator=(const SynchSafePointer &other);

template <> SynchSafePointer<void>::SynchSafePointer(void *object);
template <> void SynchSafePointer<void>::CopyFrom(const SynchSafePointer &other);
template <> SynchSafePointer<void>::~SynchSafePointer();
template <> SynchSafePointer<void> &SynchSafePointer<void>::operator=(void *object);
template <> SynchSafePointer<void> &SynchSafePointer<void>::operator=(const SynchSafePointer &other);
} // namespace Multithreading

// Targets with the vbptr at +4 use the Remove and const AddHolder entry points.
// CopyFrom (0x004F71A0) and Release (0x00538F30) for Morph are specialized in MorphCopyFrom.cpp / MorphRelease.cpp.
template <>
void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &other);
template <> void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::Release();

// FUNCTION: 0x00534A70 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer
template <>
Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer(GraphicsStructures::Morph *object)
{
    target = object;
    weak = false;
    if (target != 0)
    {
        static_cast<const GraphicsStructures::Morph *>(target)->AddHolder(this, false);
    }
}

// The +4 vbptr family uses the const AddHolder at 0x004F45B0 and Remove at
// 0x00538C90.
namespace Multithreading
{

template <class T> static inline void RegisterStrong(SynchSafePointer<T> *holder, T *object)
{
    holder->target = object;
    holder->weak = false;
    if (holder->target)
        static_cast<const T *>(holder->target)->AddHolder(holder, false);
}

template <class T> static inline void CopyStrong(SynchSafePointer<T> *holder, const SynchSafePointer<T> &other)
{
    if (holder != &other)
    {
        holder->target = other.target;
        holder->weak = other.weak;
        if (holder->target != 0)
            static_cast<const T *>(holder->target)->AddHolder(holder, holder->weak);
    }
}

template <class T> static inline SynchSafePointer<T> &AssignPtrStrong(SynchSafePointer<T> *holder, T *object)
{
    if (holder->target != object)
    {
        if (holder->target != 0)
            holder->target->Remove(holder, holder->weak);
        holder->target = object;
        holder->weak = false;
        if (object != 0)
            static_cast<const T *>(object)->AddHolder(holder, false);
    }
    return *holder;
}

template <class T> static inline void Unregister(SynchSafePointer<T> *holder)
{
    T *target = holder->target;
    if (target)
        target->Remove(holder, holder->weak);
    holder->target = 0;
}

template <> SynchSafePointer<Animation::AnimationTree>::SynchSafePointer(Animation::AnimationTree *object)
{
    RegisterStrong(this, object);
}
template <> void SynchSafePointer<Animation::AnimationTree>::CopyFrom(const SynchSafePointer &other)
{
    CopyStrong(this, other);
}
template <>
SynchSafePointer<Animation::AnimationTree> &SynchSafePointer<Animation::AnimationTree>::operator=(
    Animation::AnimationTree *object)
{
    return AssignPtrStrong(this, object);
}

template <> SynchSafePointer<Animation::ModelAnimation>::SynchSafePointer(Animation::ModelAnimation *object)
{
    RegisterStrong(this, object);
}
template <> void SynchSafePointer<Animation::ModelAnimation>::CopyFrom(const SynchSafePointer &other)
{
    CopyStrong(this, other);
}
template <>
SynchSafePointer<Animation::ModelAnimation> &SynchSafePointer<Animation::ModelAnimation>::operator=(
    Animation::ModelAnimation *object)
{
    return AssignPtrStrong(this, object);
}

template <> SynchSafePointer<Graphics::Material>::SynchSafePointer(Graphics::Material *object)
{
    RegisterStrong(this, object);
}
template <> void SynchSafePointer<Graphics::Material>::CopyFrom(const SynchSafePointer &other)
{
    CopyStrong(this, other);
}
template <>
SynchSafePointer<Graphics::Material> &SynchSafePointer<Graphics::Material>::operator=(Graphics::Material *object)
{
    return AssignPtrStrong(this, object);
}

template <> SynchSafePointer<Graphics::MaterialObject>::SynchSafePointer(Graphics::MaterialObject *object)
{
    RegisterStrong(this, object);
}
template <> void SynchSafePointer<Graphics::MaterialObject>::CopyFrom(const SynchSafePointer &other)
{
    CopyStrong(this, other);
}
template <>
SynchSafePointer<Graphics::MaterialObject> &SynchSafePointer<Graphics::MaterialObject>::operator=(
    Graphics::MaterialObject *object)
{
    return AssignPtrStrong(this, object);
}

template <> SynchSafePointer<Graphics::MaterialState>::SynchSafePointer(Graphics::MaterialState *object)
{
    RegisterStrong(this, object);
}
template <> void SynchSafePointer<Graphics::MaterialState>::CopyFrom(const SynchSafePointer &other)
{
    CopyStrong(this, other);
}
template <>
SynchSafePointer<Graphics::MaterialState> &SynchSafePointer<Graphics::MaterialState>::operator=(
    Graphics::MaterialState *object)
{
    return AssignPtrStrong(this, object);
}

template <> SynchSafePointer<Graphics::Texture>::SynchSafePointer(Graphics::Texture *object)
{
    RegisterStrong(this, object);
}
template <> void SynchSafePointer<Graphics::Texture>::CopyFrom(const SynchSafePointer &other)
{
    CopyStrong(this, other);
}
template <>
SynchSafePointer<Graphics::Texture> &SynchSafePointer<Graphics::Texture>::operator=(Graphics::Texture *object)
{
    return AssignPtrStrong(this, object);
}

template <> SynchSafePointer<GraphicsStructures::Mesh>::SynchSafePointer(GraphicsStructures::Mesh *object)
{
    RegisterStrong(this, object);
}
template <> void SynchSafePointer<GraphicsStructures::Mesh>::CopyFrom(const SynchSafePointer &other)
{
    CopyStrong(this, other);
}
template <>
SynchSafePointer<GraphicsStructures::Mesh> &SynchSafePointer<GraphicsStructures::Mesh>::operator=(
    GraphicsStructures::Mesh *object)
{
    return AssignPtrStrong(this, object);
}

template <>
SynchSafePointer<GraphicsStructures::ObjectBlueprint>::SynchSafePointer(GraphicsStructures::ObjectBlueprint *object)
{
    RegisterStrong(this, object);
}
template <> void SynchSafePointer<GraphicsStructures::ObjectBlueprint>::CopyFrom(const SynchSafePointer &other)
{
    CopyStrong(this, other);
}
template <>
SynchSafePointer<GraphicsStructures::ObjectBlueprint> &SynchSafePointer<GraphicsStructures::ObjectBlueprint>::operator=(
    GraphicsStructures::ObjectBlueprint *object)
{
    return AssignPtrStrong(this, object);
}

template <> SynchSafePointer<GraphicsStructures::Mesh>::~SynchSafePointer()
{
    Unregister(this);
}
template <> SynchSafePointer<GraphicsStructures::ObjectBlueprint>::~SynchSafePointer()
{
    Unregister(this);
}
template <> SynchSafePointer<Graphics::MaterialState>::~SynchSafePointer()
{
    Unregister(this);
}
template <> void SynchSafePointer<Graphics::Texture>::Release()
{
    Unregister(this);
}
template <> SynchSafePointer<Graphics::Texture>::~SynchSafePointer()
{
    Unregister(this);
}
template <> SynchSafePointer<Animation::AnimationTree>::~SynchSafePointer()
{
    Unregister(this);
}
template <> SynchSafePointer<Animation::ModelAnimation>::~SynchSafePointer()
{
    Unregister(this);
}
template <> SynchSafePointer<Graphics::Material>::~SynchSafePointer()
{
    Unregister(this);
}
template <> SynchSafePointer<Graphics::MaterialObject>::~SynchSafePointer()
{
    Unregister(this);
}
template <> SynchSafePointer<GraphicsStructures::Morph>::~SynchSafePointer()
{
    Unregister(this);
}

// The +4 family uses Remove and the const AddHolder for copy assignment too.
template void SynchSafePointer<Animation::AnimationTree>::MakeWeak();
template void SynchSafePointer<Animation::AnimationTree>::MakeStrong();
template SynchSafePointer<Animation::AnimationTree> &SynchSafePointer<Animation::AnimationTree>::operator=(
    const SynchSafePointer<Animation::AnimationTree> &);

template void SynchSafePointer<Animation::ModelAnimation>::MakeWeak();
template void SynchSafePointer<Animation::ModelAnimation>::MakeStrong();
template SynchSafePointer<Animation::ModelAnimation> &SynchSafePointer<Animation::ModelAnimation>::operator=(
    const SynchSafePointer<Animation::ModelAnimation> &);

template void SynchSafePointer<Graphics::Material>::MakeStrong();
template SynchSafePointer<Graphics::Material> &SynchSafePointer<Graphics::Material>::operator=(
    const SynchSafePointer<Graphics::Material> &);

template void SynchSafePointer<Graphics::MaterialObject>::MakeWeak();
template void SynchSafePointer<Graphics::MaterialObject>::MakeStrong();
template SynchSafePointer<Graphics::MaterialObject> &SynchSafePointer<Graphics::MaterialObject>::operator=(
    const SynchSafePointer<Graphics::MaterialObject> &);

template void SynchSafePointer<Graphics::MaterialState>::MakeWeak();
template void SynchSafePointer<Graphics::MaterialState>::MakeStrong();

template void SynchSafePointer<Graphics::Texture>::MakeWeak();
template void SynchSafePointer<Graphics::Texture>::MakeStrong();

template void SynchSafePointer<GraphicsStructures::Mesh>::MakeWeak();
template void SynchSafePointer<GraphicsStructures::Mesh>::MakeStrong();

template void SynchSafePointer<GraphicsStructures::ObjectBlueprint>::MakeWeak();
template void SynchSafePointer<GraphicsStructures::ObjectBlueprint>::MakeStrong();

// Type-erased holders (SynchSafePointer<int>, SynchSafePointer<void>, SynchSafePointer<::ObjectNode>)
// point to targets in the +0x04 vbptr family (Texture, Morph, AnimationTree, ObjectBlueprint, etc.),
// all of which resolve their virtual SynchSafePointerListBase identically to Graphics::Texture.
static inline Graphics::Texture *AsErasedTarget(void *object)
{
    return static_cast<Graphics::Texture *>(object);
}

static inline const Graphics::Texture *AsConstErasedTarget(const void *object)
{
    return static_cast<const Graphics::Texture *>(object);
}

template <class T> static inline void ErasedCtor(SynchSafePointer<T> *holder, T *object)
{
    holder->target = object;
    holder->weak = false;
    if (holder->target != 0)
        AsConstErasedTarget(holder->target)->AddHolder(holder, false);
}

template <class T> static inline void ErasedCopyFrom(SynchSafePointer<T> *holder, const SynchSafePointer<T> &other)
{
    if (holder != &other)
    {
        holder->target = other.target;
        holder->weak = other.weak;
        if (holder->target != 0)
            AsConstErasedTarget(holder->target)->AddHolder(holder, holder->weak);
    }
}

template <class T> static inline void ErasedRelease(SynchSafePointer<T> *holder)
{
    T *t = holder->target;
    if (t != 0)
        AsErasedTarget(t)->Remove(holder, holder->weak);
    holder->target = 0;
}

template <class T> static inline void ErasedMakeWeak(SynchSafePointer<T> *holder)
{
    if (!holder->weak)
    {
        holder->weak = true;
        if (holder->target != 0)
            AsErasedTarget(holder->target)->ReleaseStrong();
    }
}

template <class T> static inline SynchSafePointer<T> &ErasedAssignPtr(SynchSafePointer<T> *holder, T *object)
{
    if (holder->target != object)
    {
        if (holder->target != 0)
            AsErasedTarget(holder->target)->Remove(holder, holder->weak);
        holder->target = object;
        holder->weak = false;
        if (object != 0)
            AsConstErasedTarget(object)->AddHolder(holder, false);
    }
    return *holder;
}

template <class T>
static inline SynchSafePointer<T> &ErasedAssignRef(SynchSafePointer<T> *holder, const SynchSafePointer<T> &other)
{
    if (holder->target != other.target)
    {
        if (holder->target != 0)
            AsErasedTarget(holder->target)->Remove(holder, holder->weak);
        holder->target = other.target;
        holder->weak = other.weak;
        if (holder->target != 0)
            AsConstErasedTarget(holder->target)->AddHolder(holder, holder->weak);
    }
    return *holder;
}

template <> SynchSafePointer<int>::SynchSafePointer(int *object)
{
    ErasedCtor(this, object);
}
template <> void SynchSafePointer<int>::CopyFrom(const SynchSafePointer &other)
{
    ErasedCopyFrom(this, other);
}
template <> SynchSafePointer<int>::~SynchSafePointer()
{
    ErasedRelease(this);
}
template <> void SynchSafePointer<int>::MakeWeak()
{
    ErasedMakeWeak(this);
}
template <> SynchSafePointer<int> &SynchSafePointer<int>::operator=(int *object)
{
    return ErasedAssignPtr(this, object);
}
template <> SynchSafePointer<int> &SynchSafePointer<int>::operator=(const SynchSafePointer &other)
{
    return ErasedAssignRef(this, other);
}

template <> SynchSafePointer<void>::SynchSafePointer(void *object)
{
    ErasedCtor(this, object);
}
template <> void SynchSafePointer<void>::CopyFrom(const SynchSafePointer &other)
{
    ErasedCopyFrom(this, other);
}
template <> SynchSafePointer<void>::~SynchSafePointer()
{
    ErasedRelease(this);
}
template <> SynchSafePointer<void> &SynchSafePointer<void>::operator=(void *object)
{
    return ErasedAssignPtr(this, object);
}
template <> SynchSafePointer<void> &SynchSafePointer<void>::operator=(const SynchSafePointer &other)
{
    return ErasedAssignRef(this, other);
}

template <class T> bool SynchSafePointer<T>::operator==(const SynchSafePointer &other) const
{
    return target == other.target;
}

template bool SynchSafePointer<GraphicsStructures::Morph>::operator==(
    const SynchSafePointer<GraphicsStructures::Morph> &) const;
template bool SynchSafePointer<GraphicsStructures::ObjectBlueprint>::operator==(
    const SynchSafePointer<GraphicsStructures::ObjectBlueprint> &) const;

} // namespace Multithreading
