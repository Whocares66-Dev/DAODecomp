#pragma once

namespace D3DDriver
{
class ScratchTextureKey
{
  public:
    int operator<(const ScratchTextureKey &o) const;
    int width;  // +0x0 used, 1 files [thin]; also: unsigned a (used, 1 files), ?
                // width (used, 5 files), ? d (used, 3 files)
    int height; // +0x4 used, 2 files; also: unsigned b (used, 1 files), ? height
                // (used, 4 files), ? unk4 (used, 1 files)
    int format; // +0x8 used, 2 files; also: unsigned c (used, 1 files), int unk0,
                // unk4, unk8 (used, 1 files), ? format (used, 4 files)
};
} // namespace D3DDriver
