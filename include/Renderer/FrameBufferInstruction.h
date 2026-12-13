#pragma once

namespace Renderer
{
class FrameBufferInstruction
{
  public:
    enum Type
    {
        AssignFloat32 = 0,
        AssignFloat32FromResource = 1,
        AssignEclipseParameter = 2,
        AssignFloat32ToResource = 3,
        AssignVector4fFromResource = 4,
        CopyTargetToTarget = 7,
        CopyBackbufferToTarget = 8,
        BindBackBuffer = 9,
        BindTarget = 10,
        RunSemantic = 11,
        DumpRenderTarget = 13
    };

    explicit FrameBufferInstruction(Type instructionType) : enabled(0), type(instructionType)
    {
    }
    virtual ~FrameBufferInstruction()
    {
    } // slot 0, 0x0045E9B0
    virtual void Execute() = 0; // slot 1
    virtual void Refresh();     // slot 2
    unsigned char enabled;      // +0x04
    char pad_0005[3];
    Type type; // +0x08
};
} // namespace Renderer
