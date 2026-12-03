#pragma once

namespace Gff4
{
class Field
{
  public:
    static bool LabelLess(void *a, void *b);
    void StoreFloat(int offset, float *value);
    void SwapEndian();
    unsigned int unk0;     // +0x0 used, 26 files; also: int unk0 (used, 1 files), ? a
                           // (used, 11 files), ? data (used, 8 files)
    unsigned int typeWord; // +0x4 used, 22 files [width from tsv]; also: FieldSize size
                           // (used, 3 files), unsigned int typeWord (used, 2 files),
                           // unsigned short type (used, 1 files); overlapped by weaker:
                           // unsigned short unk6 +0x6
    int unk08;             // +0x8 own, 1 files; also: unsigned int offset (used, 26 files),
                           // int dataOffset (used, 1 files), volatile unsigned int offset
                           // (used, 1 files)
};
inline bool operator==(const Field &a, const Field &b)
{
    return a.unk0 == b.unk0 && a.typeWord == b.typeWord && a.unk08 == b.unk08;
}
} // namespace Gff4
