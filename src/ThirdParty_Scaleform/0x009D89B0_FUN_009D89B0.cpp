struct ChunkedByteBuffer { unsigned int position; unsigned int capacity; int unk8; unsigned char** pages; void FUN_009D79A0(unsigned int index); };
struct ByteWriter { ChunkedByteBuffer* buffer; void FUN_009D89B0(int value); };
// Writes the low two bytes of a value to the buffer.
// FUNCTION: 0x009D89B0
void ByteWriter::FUN_009D89B0(int value)
{
    ChunkedByteBuffer* b = buffer;
    unsigned int index = b->position >> 12;
    if (index >= b->capacity) b->FUN_009D79A0(index);
    unsigned char* page = b->pages[index];
    page[b->position & 0xfff] = (unsigned char)value;
    ++b->position;
    unsigned char byte = value >> 8;
    b = buffer;
    index = b->position >> 12;
    if (index >= b->capacity) b->FUN_009D79A0(index);
    b->pages[index][b->position & 0xfff] = byte;
    ++b->position;
}



