// SynchSafePointer<T>::MakeWeak for the targets whose vbptr is at +4 (one body for the family, folded by the linker);
// instantiated here on one of them, GraphicsStructures::Morph (vbtable 0x00AF9EF4 at +4).
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"

// FUNCTION: 0x004FA0E0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak
template void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak();
