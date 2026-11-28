#pragma once

namespace Graphics
{
class VertexStreamMask
{
  public:
    static const unsigned int s_usageBit[14];
    void Merge(const VertexStreamMask &other);
    void AddUsage(int usage);
    void AddTexCoord(int set);
    void AddColor(int index);
    void SetColors(unsigned char value);
    bool HasUsage(int usage) const;
    union {
        unsigned int bits;
        unsigned int usage;
    };
    unsigned int texcoordSets; // +0x4 own, 4 files; also: int unk4 (used, 1 files),
                               // unsigned int texCoordBits (structs.csv, 1 files)
    unsigned char colourSets;  // +0x8 own, 4 files; also: int unk8 (used, 1 files), unsigned
                               // char colorBits (structs.csv, 1 files)
};
} // namespace Graphics
