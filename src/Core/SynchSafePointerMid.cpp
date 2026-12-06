#include "PCH/CorePCH.h"
#include "Graphics/MaterialVertexShader.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"

// FUNCTION: 0x004FA0E0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak
template void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak();

// FUNCTION: 0x004FD430 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak();

// FUNCTION: 0x004FD450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong();

// FUNCTION: 0x004FD610 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom(
    const Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &);
