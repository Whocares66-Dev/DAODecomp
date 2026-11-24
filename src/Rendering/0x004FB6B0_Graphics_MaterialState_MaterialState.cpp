#include "Graphics/MaterialState.h"

// FUNCTION: 0x004FB6B0
Graphics::MaterialState::MaterialState(void* device)
{
    shader = 0;
    driver = device;
    valid = true;
    serial = s_nextId;
    s_nextId++;
    self = this;
    word50 = 0;
}
