#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Animation
{
class AnimationTree;
class ModelAnimation;
} // namespace Animation
namespace Graphics
{
class Material;
class MaterialObject;
class MaterialPixelShader;
class MaterialState;
class MaterialVertexShader;
class Texture;
} // namespace Graphics
namespace GraphicsStructures
{
class Mesh;
class Morph;
class ObjectBlueprint;
} // namespace GraphicsStructures

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x004FA600_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x004FA600
template <> Multithreading::SynchSafePointerList<Graphics::MaterialState>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x004FA7A0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x004FA7A0
template <> Multithreading::SynchSafePointerList<Graphics::MaterialState>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialState> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::MaterialState> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x004FCD60_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x004FCD60
template <> Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x004FCED0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x004FCED0
template <> Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// From
// src/Core/0x004FD160_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x004FD160
template <> Multithreading::SynchSafePointerList<Graphics::MaterialVertexShader>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialVertexShader> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x004FD2C0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x004FD2C0
template <> Multithreading::SynchSafePointerList<Graphics::MaterialVertexShader>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x00500D30_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00500D30
template <> Multithreading::SynchSafePointerList<Graphics::MaterialObject>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialObject> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::MaterialObject> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x005014C0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x005014C0
template <> Multithreading::SynchSafePointerList<Graphics::MaterialObject>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x00503670_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00503670
template <> Multithreading::SynchSafePointerList<Graphics::Material>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// From
// src/Core/0x005036C0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x005036C0
template <> Multithreading::SynchSafePointerList<Graphics::Material>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::Material> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::Material> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x0053C0C0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x0053C0C0
template <> Multithreading::SynchSafePointerList<Graphics::Texture>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// From
// src/Core/0x0053C110_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x0053C110
template <> Multithreading::SynchSafePointerList<Graphics::Texture>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::Texture> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::Texture> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x005554D0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x005554D0
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<GraphicsStructures::Mesh> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<GraphicsStructures::Mesh> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x00555670_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00555670
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>::SynchSafePointerList()
{
    SynchSafePointerListBase::strongCount = 0;
}

// From
// src/Core/0x00567D80_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00567D80
template <> Multithreading::SynchSafePointerList<GraphicsStructures::ObjectBlueprint>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// From
// src/Core/0x00567DD0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00567DD0
template <> Multithreading::SynchSafePointerList<GraphicsStructures::ObjectBlueprint>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<GraphicsStructures::ObjectBlueprint> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x0056B110_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x0056B110
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Morph>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x0056B340_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x0056B340
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Morph>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<GraphicsStructures::Morph> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<GraphicsStructures::Morph> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x00812F20_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00812F20
template <> Multithreading::SynchSafePointerList<Animation::AnimationTree>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x00812F70_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00812F70
template <> Multithreading::SynchSafePointerList<Animation::AnimationTree>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Animation::AnimationTree> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        Multithreading::SynchSafePointer<void> **p = &v->Back();
        ((Multithreading::SynchSafePointer<Animation::AnimationTree> *)*p)->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x00816660_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00816660
template <> Multithreading::SynchSafePointerList<Animation::ModelAnimation>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x008166B0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x008166B0
template <> Multithreading::SynchSafePointerList<Animation::ModelAnimation>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Animation::ModelAnimation> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Animation::ModelAnimation> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}
