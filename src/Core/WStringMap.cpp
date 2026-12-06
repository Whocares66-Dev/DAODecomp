#include "PCH/CorePCH.h"
#include "WStringMap.h"

// The engine's generic pointer-valued string map (PlatformWin32's cursors,
// InputModes' pushed groups, the console's names, PhysicsScene,
// FrameBufferEffect, InputNameTable and Gff4::File all construct it here). From
// src/Rendering/0x004F6EB0_NamedWStringMap_NamedWStringMap.cpp
// FUNCTION: 0x004F6EB0 WStringMap<void *>::WStringMap
template WStringMap<void *>::WStringMap(void *defaultValue);
