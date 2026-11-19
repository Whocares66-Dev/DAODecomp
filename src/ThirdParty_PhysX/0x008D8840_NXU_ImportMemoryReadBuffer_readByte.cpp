namespace NXU {

class ImportMemoryReadBuffer {
public:
    int unk0;
    unsigned char* cursor;   // +0x4
    unsigned char readByte();
};

}

// FUNCTION: 0x008D8840
unsigned char NXU::ImportMemoryReadBuffer::readByte()
{
    unsigned char* p = this->cursor;
    unsigned char v = *p;
    this->cursor = p + 1;
    return v;
}
