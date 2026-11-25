#include "Graphics/MaterialState.h"

// FUNCTION: 0x004FA100
void Graphics::MaterialState::GetMemoryFootprint(int* main, int* other)
{
    *main = 0;
    *other = 0;
    *main += GetListByteSize() + 0x9c;
    *main = *main + name.size() * 2;
    int dc = deviceStates.InlineSize();
    int sc = samplerStates.InlineSize();
    *main = *main + dc * 8 + sc * 0x44;
}
