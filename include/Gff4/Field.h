#pragma once

namespace Gff4
{
class Field
{
  public:
    static bool LabelLess(const Field &a, const Field &b);
    void StoreFloat(int offset, float *value);
    void SwapEndian();
    unsigned int label;    // +0x0 field label / ID
    unsigned int typeWord; // +0x4 type word (type + flags)
    int offset;            // +0x8 byte offset within struct data
};
inline bool operator==(const Field &a, const Field &b)
{
    return a.label == b.label && a.typeWord == b.typeWord && a.offset == b.offset;
}
} // namespace Gff4
