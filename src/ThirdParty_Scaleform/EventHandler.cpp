#include "../../include/GRenderer/EventHandler.h"

namespace ECMemory {
void __cdecl Free(void*);
}

// From src/ThirdParty_Scaleform/0x009724D0_FUN_009724D0.cpp
// FUNCTION: 0x009724D0
GRenderer::EventHandler* GRenderer::EventHandler::DeletingDestructor(unsigned char flags) {
    this->EventHandler::~EventHandler();
    if (flags & 1) ECMemory::Free(this);
    return this;
}
