struct IDirect3DVertexBuffer9;

namespace D3DDriver {

class D3DStateCache {
public:
    void SetStreamSource(unsigned int stream, IDirect3DVertexBuffer9* vertex_buffer, int offset, int stride, bool force);
    void SetStreamSourceFreq(int stream, int setting, bool force);
};

class D3DVertexStreamDriver {
public:
    int pad0[12];                       // 0x00..0x2f
    IDirect3DVertexBuffer9* vertexBuffer; // 0x30
    int pad1[5];                        // 0x34..0x47
    int frequencyMode;                  // 0x48
    int unk4C;                          // 0x4c

    bool BindStream(D3DStateCache* cache, unsigned int stream, int offset, int stride, unsigned int flags, bool force);
};
}

// FUNCTION: 0x00870150
bool D3DDriver::D3DVertexStreamDriver::BindStream(D3DStateCache* cache, unsigned int stream, int offset, int stride, unsigned int flags, bool force)
{
    int mode = frequencyMode;
    if (mode == 1 || (force && mode == 0)) {
        cache->SetStreamSourceFreq(stream, flags | 0x40000000, false);
    }
    else if (mode == 2) {
        cache->SetStreamSourceFreq(stream, 0x80000001, false);
    }
    else if (mode == 0) {
        if (unk4C != 1)
            cache->SetStreamSourceFreq(stream, unk4C, false);
    }
    cache->SetStreamSource(stream, vertexBuffer, offset, stride, false);
    return true;
}
