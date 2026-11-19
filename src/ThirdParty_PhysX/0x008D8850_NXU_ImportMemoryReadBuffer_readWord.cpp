namespace NXU {

class ImportMemoryReadBuffer {
public:
    int pad0;
    unsigned short* cursor;   // +0x4
    unsigned short readWord();
};

}

// FUNCTION: 0x008D8850
unsigned short NXU::ImportMemoryReadBuffer::readWord()
{
    unsigned short* p = this->cursor;
    unsigned short v = *p;
    this->cursor = p + 1;
    return v;
}
