#include "PCH/CorePCH.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics
{
class MaterialShader;
class Texture;
}

namespace Multithreading
{
template <> SynchSafePointer<int>::SynchSafePointer(void *object);
template <> void SynchSafePointer<int>::CopyFrom(const SynchSafePointer &other);
template <> SynchSafePointer<int>::~SynchSafePointer();
template <> void SynchSafePointer<int>::MakeWeak();
template <> SynchSafePointer<int> &SynchSafePointer<int>::operator=(int *object);
template <> SynchSafePointer<int> &SynchSafePointer<int>::operator=(const SynchSafePointer &other);

template <> SynchSafePointer<Graphics::Texture>::SynchSafePointer(void *object);
template <> SynchSafePointer<Graphics::Texture>::~SynchSafePointer();

template <> SynchSafePointer<void>::SynchSafePointer(void *object);
template <> void SynchSafePointer<void>::CopyFrom(const SynchSafePointer &other);
template <> SynchSafePointer<void>::~SynchSafePointer();
template <> SynchSafePointer<void> &SynchSafePointer<void>::operator=(void *object);
template <> SynchSafePointer<void> &SynchSafePointer<void>::operator=(const SynchSafePointer &other);

template <> SynchSafePointer<Graphics::MaterialShader>::SynchSafePointer(void *object);
template <> void SynchSafePointer<Graphics::MaterialShader>::CopyFrom(const SynchSafePointer &other);
template <> SynchSafePointer<Graphics::MaterialShader>::~SynchSafePointer();
template <> void SynchSafePointer<Graphics::MaterialShader>::MakeStrong();
template <>
SynchSafePointer<Graphics::MaterialShader> &SynchSafePointer<Graphics::MaterialShader>::operator=(
    Graphics::MaterialShader *object);
} // namespace Multithreading

#include "Animation/AnimationTree.h"
#include "Animation/ModelAnimation.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialState.h"
#include "Graphics/Texture.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Graphics/MaterialVertexShader.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"

// Targets with the vbptr at +4 use the Remove and const AddHolder entry points.
// CopyFrom (0x004F71A0) and Release (0x00538F30) for Morph are specialized in MorphCopyFrom.cpp / MorphRelease.cpp.
template <>
void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &other);
template <> void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::Release();

// FUNCTION: 0x00534A70 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer
template <> Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer(void *object)
{
    target = static_cast<GraphicsStructures::Morph *>(object);
    weak = false;
    if (target != 0)
    {
        static_cast<const GraphicsStructures::Morph *>(target)->AddHolder(this, false);
    }
}

// The +4 vbptr family uses the const AddHolder at 0x004F45B0 and Remove at
// 0x00538C90. The pixel shader uses the +0x30 family like the vertex shader.
namespace Multithreading
{

template <class T> SynchSafePointer<T> &SynchSafePointer<T>::operator=(const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
            target->Remove((unsigned int)this, weak);
        target = other.target;
        weak = other.weak;
        if (target != 0)
            static_cast<const T *>(target)->AddHolder(this, weak);
    }
    return *this;
}

template <class T> static inline void RegisterStrong(SynchSafePointer<T> *holder, void *object)
{
    holder->target = static_cast<T *>(object);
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
            holder->target->Remove(reinterpret_cast<unsigned int>(holder), holder->weak);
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
        target->Remove(reinterpret_cast<unsigned int>(holder), holder->weak);
    holder->target = 0;
}

template <> SynchSafePointer<Animation::AnimationTree>::SynchSafePointer(void *object)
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

template <> SynchSafePointer<Animation::ModelAnimation>::SynchSafePointer(void *object)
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

template <> SynchSafePointer<Graphics::Material>::SynchSafePointer(void *object)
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

template <> SynchSafePointer<Graphics::MaterialObject>::SynchSafePointer(void *object)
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

template <> SynchSafePointer<Graphics::MaterialState>::SynchSafePointer(void *object)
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

template <> SynchSafePointer<Graphics::Texture>::SynchSafePointer(void *object)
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

template <> SynchSafePointer<GraphicsStructures::Mesh>::SynchSafePointer(void *object)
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

template <> SynchSafePointer<GraphicsStructures::ObjectBlueprint>::SynchSafePointer(void *object)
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

// Explicit instantiations for concrete +0x04 vbptr targets (MakeWeak/MakeStrong/operator=(const&)).
// (Ctor(void*)/CopyFrom/operator=(T*)/Release/~dtor are specialized above to call Bucket B const AddHolder/Remove;
// Morph::CopyFrom/Release are in TemplateInstantiations.cpp;
// Texture/Mesh/Morph/MaterialState/ObjectBlueprint::operator=(const&) are in ResourceHandle.cpp.)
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

// Explicit instantiations for concrete +0x30 vbptr shader targets.
template SynchSafePointer<Graphics::MaterialPixelShader>::~SynchSafePointer();
template void SynchSafePointer<Graphics::MaterialPixelShader>::CopyFrom(
    const SynchSafePointer<Graphics::MaterialPixelShader> &);
template void SynchSafePointer<Graphics::MaterialPixelShader>::MakeWeak();
template SynchSafePointer<Graphics::MaterialPixelShader> &SynchSafePointer<Graphics::MaterialPixelShader>::operator=(
    Graphics::MaterialPixelShader *);

// Graphics::MaterialShader is the abstract base of MaterialVertexShader and MaterialPixelShader;
// both concrete subclasses place SynchSafePointerList at +0x30 with the same vbtable (0x00AF40C8).
// (operator=(const&) is already specialized in MaterialShaderManager.cpp.)
static inline Graphics::MaterialPixelShader *AsConcreteShader(Graphics::MaterialShader *shader)
{
    return static_cast<Graphics::MaterialPixelShader *>(shader);
}

template <> SynchSafePointer<Graphics::MaterialShader>::SynchSafePointer(void *object)
{
    target = static_cast<Graphics::MaterialShader *>(object);
    weak = false;
    if (target != 0)
        AsConcreteShader(target)->AddHolder(this, false);
}

template <> void SynchSafePointer<Graphics::MaterialShader>::CopyFrom(const SynchSafePointer &other)
{
    if (this != &other)
    {
        target = other.target;
        weak = other.weak;
        if (target != 0)
            AsConcreteShader(target)->AddHolder(this, weak);
    }
}

template <> SynchSafePointer<Graphics::MaterialShader>::~SynchSafePointer()
{
    Graphics::MaterialShader *t = target;
    if (t != 0)
        AsConcreteShader(t)->RemoveHolder((unsigned int)this, weak);
    target = 0;
}

template <> void SynchSafePointer<Graphics::MaterialShader>::MakeStrong()
{
    if (weak == true)
    {
        Graphics::MaterialShader *t = target;
        weak = false;
        if (t != 0)
            AsConcreteShader(t)->AcquireStrong();
    }
}

template <>
SynchSafePointer<Graphics::MaterialShader> &SynchSafePointer<Graphics::MaterialShader>::operator=(
    Graphics::MaterialShader *object)
{
    if (target != object)
    {
        if (target != 0)
            AsConcreteShader(target)->RemoveHolder((unsigned int)this, weak);
        target = object;
        weak = false;
        if (object != 0)
            AsConcreteShader(object)->AddHolder(this, false);
    }
    return *this;
}

// Type-erased holders (SynchSafePointer<int>, SynchSafePointer<void>, SynchSafePointer<::ObjectNode>)
// point to targets in the +0x04 vbptr family (Texture, Morph, AnimationTree, ObjectBlueprint, etc.),
// all of which resolve their virtual SynchSafePointerListBase identically to Graphics::Texture.
static inline Graphics::Texture *AsErasedTarget(void *object)
{
    return static_cast<Graphics::Texture *>(object);
}

template <class T> static inline void ErasedCtor(SynchSafePointer<T> *holder, void *object)
{
    holder->target = static_cast<T *>(object);
    holder->weak = false;
    if (holder->target != 0)
        static_cast<const Graphics::Texture *>(AsErasedTarget(holder->target))->AddHolder(holder, false);
}

template <class T>
static inline void ErasedCopyFrom(SynchSafePointer<T> *holder, const SynchSafePointer<T> &other)
{
    if (holder != &other)
    {
        holder->target = other.target;
        holder->weak = other.weak;
        if (holder->target != 0)
            static_cast<const Graphics::Texture *>(AsErasedTarget(holder->target))->AddHolder(holder, holder->weak);
    }
}

template <class T> static inline void ErasedRelease(SynchSafePointer<T> *holder)
{
    T *t = holder->target;
    if (t != 0)
        AsErasedTarget(t)->Remove((unsigned int)holder, holder->weak);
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

template <class T> static inline void ErasedMakeStrong(SynchSafePointer<T> *holder)
{
    if (holder->weak == true)
    {
        T *t = holder->target;
        holder->weak = false;
        if (t != 0)
            AsErasedTarget(t)->AcquireStrong();
    }
}

template <class T> static inline SynchSafePointer<T> &ErasedAssignPtr(SynchSafePointer<T> *holder, T *object)
{
    if (holder->target != object)
    {
        if (holder->target != 0)
            AsErasedTarget(holder->target)->Remove((unsigned int)holder, holder->weak);
        holder->target = object;
        holder->weak = false;
        if (object != 0)
            static_cast<const Graphics::Texture *>(AsErasedTarget(object))->AddHolder(holder, false);
    }
    return *holder;
}

template <class T>
static inline SynchSafePointer<T> &ErasedAssignRef(SynchSafePointer<T> *holder, const SynchSafePointer<T> &other)
{
    if (holder->target != other.target)
    {
        if (holder->target != 0)
            AsErasedTarget(holder->target)->Remove((unsigned int)holder, holder->weak);
        holder->target = other.target;
        holder->weak = other.weak;
        if (holder->target != 0)
            static_cast<const Graphics::Texture *>(AsErasedTarget(holder->target))->AddHolder(holder, holder->weak);
    }
    return *holder;
}

template <> SynchSafePointer<int>::SynchSafePointer(void *object)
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
