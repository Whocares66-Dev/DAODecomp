namespace NXU {
struct ImportMemoryReadBuffer {
    int unk00;
    int* unk04;   // read cursor: returns *cursor, then advances it by one dword

    int readDword();
};
}

// FUNCTION: 0x008D8860
int NXU::ImportMemoryReadBuffer::readDword()
{
    int* p = unk04;
    int v = *p;
    unk04 = p + 1;
    return v;
}
