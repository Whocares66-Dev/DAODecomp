// SynchSafePointer<T>::SynchSafePointer for the targets whose vbptr is at +0x30 (one body for the family, folded by the
// linker); instantiated here on one of them, Graphics::MaterialVertexShader (vbtable 0x00AF40C8 at +0x30).
#include "Graphics/MaterialVertexShader.h"
#include "Multithreading/SynchSafePointerBodies.h"

// FUNCTION: 0x004D7420 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer(void*);
