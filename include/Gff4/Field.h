#pragma once

namespace Gff4
{
class Field
{
  public:
    static bool LabelLess(const Field &a, const Field &b);
    void StoreFloat(int offset, const float *value);
    void SwapEndian();
    unsigned int label;    // +0x0 field label / ID
    unsigned int typeWord; // +0x4 type word (type + flags)
    int offset;            // +0x8 byte offset within struct data
};
// out of line (0x004D5190): std::_Mismatch<const Field *> 0x004D94E0 calls it
bool operator==(const Field &a, const Field &b);

// A field's data offset, read as unsigned (the volatile form rereads it).
__forceinline unsigned int GetFieldOffset(const Field *field)
{
    return field->offset;
}

__forceinline unsigned int GetFieldOffset(const volatile Field *field)
{
    return field->offset;
}
} // namespace Gff4
