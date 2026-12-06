#include "PCH/CorePCH.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"

template <>
void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &other);

// FUNCTION: 0x0054EB00 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer
template Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &);
