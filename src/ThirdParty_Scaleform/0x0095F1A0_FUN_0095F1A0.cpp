class PagedByteReader
{
public:
    char pad0[4]; unsigned unk04;
    unsigned short unk08, unk0A, unk0C, unk0E;
    unsigned Read(unsigned idx, int* out);
    void FUN_0095F1A0(unsigned idx);
};
// Reads four packed values into consecutive 16-bit fields.
// FUNCTION: 0x0095F1A0
void PagedByteReader::FUN_0095F1A0(unsigned idx)
{
    int value;
    unk04 = idx;
    idx += Read(idx, &value);
    unk04 = idx;
    unk08 = (unsigned short)value;
    idx += Read(idx, &value);
    unk04 = idx;
    unk0A = (unsigned short)value;
    idx += Read(idx, &value);
    unk04 = idx;
    unk0C = (unsigned short)value;
    idx += Read(idx, &value);
    unk04 = idx;
    unk0E = (unsigned short)value;
}
