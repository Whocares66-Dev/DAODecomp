namespace D3DDriver {
struct D3DStateCache {
    void Flush(int unused);
    void SetStreamSource(unsigned int stream, void* vertex_buffer, int offset, int stride, bool force);
};

struct D3DDeviceStateCache : D3DStateCache {
    char pad0[0x2fd8];
    void* unk2FD8;
    unsigned int unk2FDC;
    unsigned int unk2FE0;
    void DrawIndexedPrimitiveUP(unsigned int primitiveType, unsigned int minVertexIndex, unsigned int numVertices, unsigned int primitiveCount, void* indexData, unsigned int indexFormat, void* vertexData, unsigned int stride);
};
}

// FUNCTION: 0x0086F4E0
void D3DDriver::D3DDeviceStateCache::DrawIndexedPrimitiveUP(unsigned int primitiveType, unsigned int minVertexIndex, unsigned int numVertices, unsigned int primitiveCount, void* indexData, unsigned int indexFormat, void* vertexData, unsigned int stride)
{
    this->Flush(0);
    void* device = *(void**)this;
    typedef void (__stdcall *DrawFn)(void*, unsigned int, unsigned int, unsigned int, unsigned int, void*, unsigned int, void*, unsigned int);
    void** vtbl = *(void***)device;
    DrawFn fn = (DrawFn)vtbl[0x54];
    fn(device, primitiveType, minVertexIndex, numVertices, primitiveCount, indexData, indexFormat, vertexData, stride);
    this->SetStreamSource(0, this->unk2FD8, this->unk2FDC, this->unk2FE0, true);
}
