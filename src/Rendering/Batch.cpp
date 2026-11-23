#include "../../include/Graphics/Batch.h"

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

// From src/Rendering/0x00870890_Graphics_Batch_Batch.cpp
// FUNCTION: 0x00870890
Graphics::Batch::Batch(int a, bool b)
    : unk8(a), indexed(b)
{
}

// From src/Rendering/0x00870910_Graphics_Batch_Batch.cpp
// FUNCTION: 0x00870910
Graphics::Batch::~Batch()
{
}
