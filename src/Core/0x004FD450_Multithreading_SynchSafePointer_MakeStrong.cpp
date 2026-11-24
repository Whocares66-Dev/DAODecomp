// SynchSafePointer<T>::MakeStrong for the targets whose vbptr is at +0x30 (one body for the family, folded by the
// linker); instantiated here on one of them, Graphics::MaterialVertexShader (vbtable 0x00AF40C8 at +0x30).
#include "Graphics/MaterialVertexShader.h"
#include "Multithreading/SynchSafePointerBodies.h"

// FUNCTION: 0x004FD450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong();
