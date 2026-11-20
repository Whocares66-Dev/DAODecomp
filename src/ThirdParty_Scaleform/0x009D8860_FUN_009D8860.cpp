struct ChunkedByteBuffer { unsigned int unk0; unsigned int unk4; unsigned int unk8; void** unkC; unsigned int unk10; void FUN_009D79A0(unsigned int index); };
struct ByteWriter { ChunkedByteBuffer* unk0; void Write16(unsigned int value); };
// Writes a 16-bit value as two low-to-high bytes.
// FUNCTION: 0x009D8860
void ByteWriter::Write16(unsigned int value)
{
    ChunkedByteBuffer* buffer = unk0;
    unsigned int page = buffer->unk0 >> 12;
    if (page >= buffer->unk4) buffer->FUN_009D79A0(page);
    ((unsigned char*)buffer->unkC[page])[buffer->unk0 & 0xfff] = (unsigned char)value;
    buffer->unk0++;
    unsigned char second = (unsigned char)(value >> 8);
    buffer = unk0;
    page = buffer->unk0 >> 12;
    if (page >= buffer->unk4) buffer->FUN_009D79A0(page);
    ((unsigned char*)buffer->unkC[page])[buffer->unk0 & 0xfff] = second;
    buffer->unk0++;
}
