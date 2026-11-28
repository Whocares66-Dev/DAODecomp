#pragma once

namespace Renderer
{
class FrameBufferInstruction
{
  public:
    FrameBufferInstruction();
    explicit FrameBufferInstruction(int instructionType) : enabled(0), unk8(instructionType)
    {
    }
    virtual ~FrameBufferInstruction()
    {
    }                           // slot 0, 0x0045E9B0
    virtual void Execute() = 0; // slot 1
    virtual void Refresh();     // slot 2
    union {
        unsigned char enabled;
        unsigned char unk4;
        unsigned char field4;
    }; // +0x4
    char pad_0005[3];
    union {
        int unk8;
        int field8;
        int pad8;
    }; // +0x8
};
} // namespace Renderer
