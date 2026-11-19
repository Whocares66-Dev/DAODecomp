namespace NXU {

struct Raw8 {
    unsigned int lo;
    unsigned int hi;
};

class ImportMemoryReadBuffer {
public:
    int pad0;
    Raw8* cursor;   // +0x4
    double readDouble();
};

}

// FUNCTION: 0x008D8890
double NXU::ImportMemoryReadBuffer::readDouble()
{
    Raw8* p = this->cursor;
    union {
        double d;
        Raw8 r;
    } v;
    v.r = *p;
    this->cursor = p + 1;
    return v.d;
}
