#pragma once
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialVertexShader.h"
#include "Multithreading/SynchSafePointerListOps.h"
#include "Multithreading/SynchSafePointerRegistration.h"

// The two shader types fold to 0x004D74A0. Their virtual base is reached via
// +0x30 and the calls go to RemoveHolder (0x004D7220) and AddHolder (0x004D7360).

namespace Multithreading
{
inline void RegisterHolder(Graphics::MaterialVertexShader *object,
                           SynchSafePointer<Graphics::MaterialVertexShader> *holder, bool weak)
{
    object->AddHolder(holder, weak);
}

inline void UnregisterHolder(Graphics::MaterialVertexShader *object,
                             SynchSafePointer<Graphics::MaterialVertexShader> *holder, bool weak)
{
    object->RemoveHolder(holder, weak);
}

inline void RegisterHolder(Graphics::MaterialPixelShader *object,
                           SynchSafePointer<Graphics::MaterialPixelShader> *holder, bool weak)
{
    object->AddHolder(holder, weak);
}

inline void UnregisterHolder(Graphics::MaterialPixelShader *object,
                             SynchSafePointer<Graphics::MaterialPixelShader> *holder, bool weak)
{
    object->RemoveHolder(holder, weak);
}

} // namespace Multithreading

#include "Multithreading/SynchSafePointerBodies.h"
#include "Multithreading/SynchSafePointerAssign.h"
