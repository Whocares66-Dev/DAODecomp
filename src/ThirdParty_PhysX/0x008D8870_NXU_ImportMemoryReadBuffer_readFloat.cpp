namespace NXU {

class ImportMemoryReadBuffer {
public:
    int pad0;
    unsigned int* cursor;   // +0x4
    float readFloat();
};

}

// FUNCTION: 0x008D8870
float NXU::ImportMemoryReadBuffer::readFloat()
{
    unsigned int* next = this->cursor + 1;
    unsigned int v = next[-1];
    this->cursor = next;
    return *(float*)&v;
}
