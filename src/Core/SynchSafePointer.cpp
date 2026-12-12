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
// Morph CopyFrom (0x004F71A0) is instantiated in MaterialObjectManager.cpp.
extern template void SynchSafePointer<GraphicsStructures::Morph>::CopyFrom(
    const SynchSafePointer<GraphicsStructures::Morph> &);

// FUNCTION: 0x00534A70 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer
template SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer(GraphicsStructures::Morph *);
template SynchSafePointer<GraphicsStructures::Morph>::~SynchSafePointer();

// Texture's constructor and destructor are explicit specializations in SynchSafePointer.h.
template <> SynchSafePointer<Graphics::Texture>::SynchSafePointer(Graphics::Texture *object)
{
    target = object;
    weak = false;
    if (target)
        RegisterHolder(target, this, false);
}

template <> SynchSafePointer<Graphics::Texture>::~SynchSafePointer()
{
    if (target)
        UnregisterHolder(target, this, weak);
    target = 0;
}

template void SynchSafePointer<Graphics::Texture>::Release();

template SynchSafePointer<Animation::AnimationTree>::SynchSafePointer(Animation::AnimationTree *);
template void SynchSafePointer<Animation::AnimationTree>::CopyFrom(const SynchSafePointer<Animation::AnimationTree> &);
template SynchSafePointer<Animation::AnimationTree> &SynchSafePointer<Animation::AnimationTree>::operator=(
    Animation::AnimationTree *);

template SynchSafePointer<Animation::ModelAnimation>::SynchSafePointer(Animation::ModelAnimation *);
template SynchSafePointer<Animation::ModelAnimation>::~SynchSafePointer();
template void SynchSafePointer<Animation::ModelAnimation>::CopyFrom(
    const SynchSafePointer<Animation::ModelAnimation> &);
template SynchSafePointer<Animation::ModelAnimation> &SynchSafePointer<Animation::ModelAnimation>::operator=(
    Animation::ModelAnimation *);

template SynchSafePointer<Graphics::Material>::SynchSafePointer(Graphics::Material *);
template SynchSafePointer<Graphics::Material>::~SynchSafePointer();
template void SynchSafePointer<Graphics::Material>::CopyFrom(const SynchSafePointer<Graphics::Material> &);
template SynchSafePointer<Graphics::Material> &SynchSafePointer<Graphics::Material>::operator=(Graphics::Material *);

template SynchSafePointer<Graphics::MaterialObject>::SynchSafePointer(Graphics::MaterialObject *);
template SynchSafePointer<Graphics::MaterialObject>::~SynchSafePointer();
template void SynchSafePointer<Graphics::MaterialObject>::CopyFrom(const SynchSafePointer<Graphics::MaterialObject> &);
template SynchSafePointer<Graphics::MaterialObject> &SynchSafePointer<Graphics::MaterialObject>::operator=(
    Graphics::MaterialObject *);

template SynchSafePointer<Graphics::MaterialState>::SynchSafePointer(Graphics::MaterialState *);
template SynchSafePointer<Graphics::MaterialState>::~SynchSafePointer();
template void SynchSafePointer<Graphics::MaterialState>::CopyFrom(const SynchSafePointer<Graphics::MaterialState> &);
template SynchSafePointer<Graphics::MaterialState> &SynchSafePointer<Graphics::MaterialState>::operator=(
    Graphics::MaterialState *);

template void SynchSafePointer<Graphics::Texture>::CopyFrom(const SynchSafePointer<Graphics::Texture> &);
template SynchSafePointer<Graphics::Texture> &SynchSafePointer<Graphics::Texture>::operator=(Graphics::Texture *);

template SynchSafePointer<GraphicsStructures::Mesh>::SynchSafePointer(GraphicsStructures::Mesh *);
template SynchSafePointer<GraphicsStructures::Mesh>::~SynchSafePointer();
template void SynchSafePointer<GraphicsStructures::Mesh>::CopyFrom(const SynchSafePointer<GraphicsStructures::Mesh> &);
template SynchSafePointer<GraphicsStructures::Mesh> &SynchSafePointer<GraphicsStructures::Mesh>::operator=(
    GraphicsStructures::Mesh *);

template SynchSafePointer<GraphicsStructures::ObjectBlueprint>::SynchSafePointer(GraphicsStructures::ObjectBlueprint *);
template SynchSafePointer<GraphicsStructures::ObjectBlueprint>::~SynchSafePointer();
template void SynchSafePointer<GraphicsStructures::ObjectBlueprint>::CopyFrom(
    const SynchSafePointer<GraphicsStructures::ObjectBlueprint> &);
template SynchSafePointer<GraphicsStructures::ObjectBlueprint> &SynchSafePointer<
    GraphicsStructures::ObjectBlueprint>::operator=(GraphicsStructures::ObjectBlueprint *);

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

template <class T> bool SynchSafePointer<T>::operator==(const SynchSafePointer &other) const
{
    return target == other.target;
}

template bool SynchSafePointer<GraphicsStructures::Morph>::operator==(
    const SynchSafePointer<GraphicsStructures::Morph> &) const;
template bool SynchSafePointer<GraphicsStructures::ObjectBlueprint>::operator==(
    const SynchSafePointer<GraphicsStructures::ObjectBlueprint> &) const;

} // namespace Multithreading
