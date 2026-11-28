#pragma once
#include "Graphics/MaterialStateEntry.h"

namespace Graphics
{
// One sampler state of a MaterialState (MaterialState::samplerStates; the exe's
// vector of them is named std::vector<MaterialSamplerState>). AddSamplerState
// 0x004FB8B0 builds one on the stack and destroys it through
// MaterialStateEntry::~MaterialStateEntry (0x004FA860): the element type is
// MaterialStateEntry, 0x44 bytes.
typedef MaterialStateEntry MaterialSamplerState;
} // namespace Graphics
