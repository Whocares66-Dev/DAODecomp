#include "../../include/Renderer/FrameBufferInstruction.h"

// From src/Rendering/0x0045D070_Renderer_FrameBufferInstruction_FrameBufferInstruction.cpp
// FUNCTION: 0x0045D070 Renderer::FrameBufferInstruction::~FrameBufferInstruction

// The default type is the float-assignment instruction (0). Keeping this
// constructor out of line also emits the base vftable and inline destructor.
Renderer::FrameBufferInstruction::FrameBufferInstruction() : enabled(0), unk8(0) {}
