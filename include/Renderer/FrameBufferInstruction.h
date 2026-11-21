#pragma once

namespace Renderer {
class FrameBufferInstruction {
public:
    virtual ~FrameBufferInstruction();  // slot 0, 0x0045E9B0
    virtual /*?*/ void _purecall(/* signature not read: see the disassembly */) = 0;  /* new slot 1, not yet matched, pure */
    virtual void Refresh();  /* new slot 2, not yet matched, named after Renderer::FBIBindBackBuffer::Refresh */
    unsigned char enabled;  // +0x4 base-of-matched, 4 files; also: unsigned char unk4 (base-of-matched, 4 files), ? field4 (base-of-matched, 1 files), bool unk4 (used, 1 files)
    char pad_0005[0x3];  // +0x5 unproven
    int unk8;  // +0x8 base-of-matched, 7 files; also: int field8 (base-of-matched, 1 files)
};
}
