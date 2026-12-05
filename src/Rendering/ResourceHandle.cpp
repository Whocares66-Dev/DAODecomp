#include "PCH/GraphicsPCH.h"
#include "ResourceHandle.h"
#include "Graphics/Texture.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/Morph.h"
#include "Graphics/MaterialState.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Multithreading/SynchSafePointer.h"

// SynchSafePointer<T>::operator=: one body for every T whose virtual
// SynchSafePointerListBase sits behind the target's vbtable at +4 (the linker
// folds the instantiations); defined here for its first user,
// FBTextureResource's texture.
// FUNCTION: 0x004F4710
template <class T>
inline __declspec(noinline) Multithreading::SynchSafePointer<T> &Multithreading::SynchSafePointer<T>::operator=(
    const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
            target->Remove(reinterpret_cast<unsigned int>(this), weak);
        target = other.target;
        weak = other.weak;
        if (target != 0)
            static_cast<const T *>(target)->AddHolder(this, weak);
    }
    return *this;
}
template Multithreading::SynchSafePointer<Graphics::Texture> &Multithreading::SynchSafePointer<
    Graphics::Texture>::operator=(const Multithreading::SynchSafePointer<Graphics::Texture> &);
template Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &Multithreading::SynchSafePointer<
    GraphicsStructures::Mesh>::operator=(const Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &);
template Multithreading::SynchSafePointer<GraphicsStructures::Morph> &Multithreading::SynchSafePointer<
    GraphicsStructures::Morph>::operator=(const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &);
template Multithreading::SynchSafePointer<Graphics::MaterialState> &Multithreading::SynchSafePointer<
    Graphics::MaterialState>::operator=(const Multithreading::SynchSafePointer<Graphics::MaterialState> &);
// Object.cpp fills a vector of blueprint pointers (std::_Fill) with it.
template Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> &Multithreading::
    SynchSafePointer<GraphicsStructures::ObjectBlueprint>::operator=(
        const Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> &);

// folded in the exe with Stub::GetDword_0x0 (0x004621C0)
void *ResourceHandle::GetDword_0x0()
{
    return target;
}
