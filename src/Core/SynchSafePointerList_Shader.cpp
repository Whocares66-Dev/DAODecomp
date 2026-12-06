#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Graphics
{
class MaterialPixelShader;
class MaterialVertexShader;
} // namespace Graphics

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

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
