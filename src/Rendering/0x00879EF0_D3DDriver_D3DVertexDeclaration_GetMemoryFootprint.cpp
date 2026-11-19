namespace D3DDriver {

class D3DVertexDeclaration {
public:
    int unk0[2];
    void* vertexElements;   // +8, D3DVERTEXELEMENT9 array ended by Stream 0xff
    void* d3dDeclaration;   // +0x10
    void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
};

}

// FUNCTION: 0x00879EF0
void D3DDriver::D3DVertexDeclaration::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
    *bytes = 0;
    *other = 0;
    *bytes = *bytes + 0x18;
    short* p = (short*)vertexElements;
    short s = *p;
    while (s != 0xff) {
        *bytes = *bytes + 8;
        p += 4;
        s = *p;
    }
}
