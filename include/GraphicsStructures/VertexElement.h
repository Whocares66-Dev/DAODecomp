#pragma once

namespace GraphicsStructures
{
class VertexElement
{
  public:
    VertexElement();
    VertexElement &operator=(const VertexElement &source);
    int stream;     // +0x0 own, 2 files; also: int unk0 (used, 1 files), ? stream
                    // (used, 2 files)
    int unk4;       // +0x4 own, 2 files; also: int offset (used, 2 files), unsigned int
                    // offset (used, 1 files)
    int unk8;       // +0x8 own, 2 files; also: int type (used, 2 files), unsigned int
                    // type (used, 1 files)
    int usage;      // +0xC own, 3 files; also: int method (used, 1 files), int unk1
                    // (used, 1 files)
    int usageIndex; // +0x10 own, 3 files; also: int usage (used, 1 files), int
                    // unk2 (used, 1 files)
    int unk14;      // +0x14 own, 2 files; also: int usageIndex (used, 1 files), int
                    // extra (used, 1 files), int unk3 (used, 1 files)
};
} // namespace GraphicsStructures
